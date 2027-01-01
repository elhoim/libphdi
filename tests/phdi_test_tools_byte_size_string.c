/*
 * Tools byte size string functions test program
 *
 * Copyright (C) 2015-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "phdi_test_function_hooks.h"
#include "phdi_test_libcerror.h"
#include "phdi_test_macros.h"
#include "phdi_test_unused.h"

#include "../phditools/byte_size_string.h"

/* Tests the byte_size_string_create function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_byte_size_string_create(
     void )
{
	system_character_t byte_size_string[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases with mebibyte units across factors 0..6
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          512,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          2047,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 16 * 1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 2 * 1024 * 1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 3 * 1024 * 1024 * 1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 4 * 1024 * 1024 * 1024 * 1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 5 * 1024 * 1024 * 1024 * 1024 * 1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 6 * 1024 * 1024 * 1024 * 1024 * 1024 * 1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test megabyte units
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          2500000,
	          BYTE_SIZE_STRING_UNIT_MEGABYTE,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = byte_size_string_create(
	          NULL,
	          32,
	          512,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_create(
	          byte_size_string,
	          8,
	          512,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the byte_size_string_convert function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_byte_size_string_convert(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t size            = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = byte_size_string_convert(
	          _SYSTEM_STRING( "512 B" ),
	          5,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 512 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "512" ),
	          3,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 512 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 MiB" ),
	          5,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2 * 1024 * 1024 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1.255 MB" ),
	          8,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "3 GiB" ),
	          5,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 3 * 1024 * 1024 * 1024 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "4 TiB" ),
	          5,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "5 PiB" ),
	          5,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "6 EiB" ),
	          5,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 ZiB" ),
	          5,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 YiB" ),
	          5,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = byte_size_string_convert(
	          NULL,
	          5,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "512 B" ),
	          5,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "512 X" ),
	          5,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 KiB" ),
	          5,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( PHDI_TEST_FUNCTION_HOOKS )

/* Tests the byte size string functions with C library functions failing
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_byte_size_string_function_errors(
     void )
{
	system_character_t byte_size_string[ 16 ];

	libcerror_error_t *error = NULL;
	uint64_t size            = 0;
	int result               = 0;

	/* Formatting the string fails, with and without a fraction
	 */
	phdi_test_snprintf_attempts_before_fail = 0;

	result = byte_size_string_create(
	          byte_size_string,
	          16,
	          1536,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	phdi_test_snprintf_attempts_before_fail = -1;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	phdi_test_snprintf_attempts_before_fail = 0;

	result = byte_size_string_create(
	          byte_size_string,
	          16,
	          20480,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	phdi_test_snprintf_attempts_before_fail = -1;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_LOCALECONV )

	/* The decimal point of the locale cannot be determined, while without that failure
	 * the same string can be converted
	 */
	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 MiB" ),
	          6,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 1048576 );

	phdi_test_localeconv_attempts_before_fail = 0;

	result = byte_size_string_create(
	          byte_size_string,
	          16,
	          1536,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	phdi_test_localeconv_attempts_before_fail = -1;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	phdi_test_localeconv_attempts_before_fail = 0;

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 MiB" ),
	          6,
	          &size,
	          &error );

	phdi_test_localeconv_attempts_before_fail = -1;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_LOCALECONV ) */

	return( 1 );

on_error:
#if defined( HAVE_LOCALECONV )
	phdi_test_localeconv_attempts_before_fail = -1;
#endif
	phdi_test_snprintf_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( PHDI_TEST_FUNCTION_HOOKS ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc PHDI_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] PHDI_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc PHDI_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] PHDI_TEST_ATTRIBUTE_UNUSED )
#endif
{
	PHDI_TEST_UNREFERENCED_PARAMETER( argc )
	PHDI_TEST_UNREFERENCED_PARAMETER( argv )

	PHDI_TEST_RUN(
	 "byte_size_string_create",
	 phdi_test_tools_byte_size_string_create );

	PHDI_TEST_RUN(
	 "byte_size_string_convert",
	 phdi_test_tools_byte_size_string_convert );

#if defined( PHDI_TEST_FUNCTION_HOOKS )

	PHDI_TEST_RUN(
	 "byte_size_string function errors",
	 phdi_test_tools_byte_size_string_function_errors );

#endif /* defined( PHDI_TEST_FUNCTION_HOOKS ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
