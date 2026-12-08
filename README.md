# Converter: Docker Usage

A C11 command-line application for converting measurements and temperatures, built with CMake and packaged as a multi-stage Docker image.

## Prerequisites

- Docker Engine with the `docker` CLI
- A terminal for interactive use
- The project's `Dockerfile`, `CMakeLists.txt`, `src/`, and `include/` directories

## 1. Build the Docker image

From the project root:

```bash
cd ~/git/converter
docker build -t converter:2.0 .
```

The final `.` is the Docker build context. Do not replace it with `*`.

Verify the image:

```bash
docker images converter
```

The Dockerfile should install `libargon2-dev` in the build stage and `libargon2-1` in the runtime stage. If it uses `cmake --install build`, `CMakeLists.txt` must include:

```cmake
install(TARGETS converter RUNTIME DESTINATION bin)
```

## 2. Set up password authentication

Version 2 expects an **Argon2id encoded password hash** in a file mounted at `/run/secrets/converter_password_hash`. The plaintext password must not be hardcoded in the C source, Dockerfile, or image.

Install the hash generator's dependency on Debian/Parrot OS:

```bash
sudo apt update
sudo apt install libargon2-dev
```

If your repository includes `tools/generate_hash.c`, compile it:

```bash
gcc -Wall -Wextra -O2 tools/generate_hash.c -largon2 -o tools/generate_hash
```

Generate a **new** password hash interactively:

```bash
./tools/generate_hash
```

The utility prints an encoded hash beginning with `$argon2id$`. Copy **only that hash line** to a local file outside the repository:

```bash
mkdir -p "$HOME/.config/converter"
chmod 700 "$HOME/.config/converter"
nano "$HOME/.config/converter/password.hash"
chmod 600 "$HOME/.config/converter/password.hash"
```

Do not commit the hash file or put it in the Docker build context. The hash is not plaintext, but still requires protection against offline guessing.

> **Permissions:** The runtime container uses an unprivileged `converteruser`. A host file with mode `600` may not be readable by that user. For a simple local setup, run the container with your host UID/GID (see next section), assuming the file is owned by that UID and the host filesystem supports normal Unix permissions.

## 3. Run the Docker image

Recommended command for a local Linux host:

```bash
docker run -it --rm \
  --user "$(id -u):$(id -g)" \
  --mount "type=bind,src=$HOME/.config/converter/password.hash,dst=/run/secrets/converter_password_hash,readonly" \
  converter:2.0
```

- `-i` keeps standard input open.
- `-t` allocates a terminal, needed for hidden password entry and the interactive menu.
- `--rm` removes the stopped container.
- `--user` lets the container process read the host-owned, mode-`600` hash file on a typical Linux setup.
- `--mount ... readonly` makes the hash available without baking it into the image.

When prompted, type the password you selected when generating the hash. The password will not be echoed. After successful authentication, use the converter's menu to convert temperatures and measurements.

**Do not** pass the password as a Docker command-line argument. That was the behavior of the original version, not the updated authentication flow.

## 4. Troubleshooting

### CMake cannot find Argon2

If the build reports `Could not find ARGON2_LIBRARY`, add `libargon2-dev` to the **builder** stage of your Dockerfile and rebuild:

```bash
docker build --progress=plain -t converter:2.0 .
```

### Hash file not found

Check the host file exists:

```bash
ls -l "$HOME/.config/converter/password.hash"
```

The application expects the mounted path `/run/secrets/converter_password_hash` unless `CONVERTER_HASH_FILE` is configured differently.

### Authentication configuration unavailable

Check the bind mount and file permissions. With a mode-`600` file, the process inside the container must have the owning UID or another explicitly granted permission.

### Terminal required

Run with `-it`, not just `docker run converter:2.0`.

### `clear` or `date` not found

Ensure the runtime stage installs `ncurses-bin` and `coreutils` because the C application invokes these external commands.

### Docker image builds but executable is missing

Your CMake configuration writes the executable to the source tree's `bin/` directory. If the Dockerfile copies from `/opt/converter/bin/converter`, make sure the `install(TARGETS converter RUNTIME DESTINATION bin)` rule is present and `cmake --install build` ran successfully.

## 5. Useful commands

```bash
# List images
docker images

# List running containers
docker ps

# List all containers
docker ps -a

# Remove the image when no longer needed
docker rmi converter:2.0
```

## Security notes

- Use a new, strong password; do not reuse the password formerly embedded in `main.c`.
- Keep password hashes and secrets outside Git and Docker images.
- Avoid putting plaintext passwords in shell history, command arguments, or environment variables.
- Protect the host account and Docker daemon. Anyone who controls the executable or container can potentially bypass application-level authentication.
- The sample C authentication implementation should be hardened for production use, including terminal restoration on interruption and rejecting oversized input.
