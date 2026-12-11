/*
 * THIS FILE IS A PART OF THE ETSSOS PROJECT AND IS LICENSED UNDER THE MIT LICENSE
 * 
 * SEE (LICENSE)[/LICENSE] FOR MORE INFORMATION
 *
 *
 * NAME       : libc/string.h
 * DESCRIPTION: String utilities
 */

#ifndef _ETSSOS_LIBC_STRING_H_
#define _ETSSOS_LIBC_STRING_H_

#include <stdint.h>

int16_t  strlen(char const* const);
int16_t  strncmp(char const* const, char const* const, uint32_t const);
int16_t  strcmp(char const* const, char const* const);
uint32_t strtoul(char const* const, char** const, uint8_t const);

#endif /* _ETSSOS_LIBC_STRING_H_ */
