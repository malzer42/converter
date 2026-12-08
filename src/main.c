/* 
 * File: converter.c
 * Programmer(s): Pierre Abraham Mulamba.... pmulamba@gmail.com (C) 2024
 * Date of creaton (modification): 20240922 (20240922)
 * Description: commander in Chief of the converter program
 *
 */

/* ==========================================================================================================

						main -- entry point

------------------------------------------------------------------------------------------------------------*/
#include "converter.h"
#include "auth.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    system("clear");
    system("date");

    if (!authenticate()) {
        fprintf(stderr,
            "\nAuthentication failed.\n"
            "Access denied.\n"
        );

        return EXIT_FAILURE;
    }

    system("clear");

    printf("\nAuthentication successful!\n\n");

    menu();

    return EXIT_SUCCESS;
}
