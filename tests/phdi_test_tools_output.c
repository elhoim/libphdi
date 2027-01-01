/*
 * Tools output functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "phdi_test_function_hooks.h"
#include "phdi_test_libcerror.h"
#include "phdi_test_macros.h"
#include "phdi_test_unused.h"

#include "../phditools/phditools_output.h"

/* Tests the phditools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = phditools_output_initialize(
	          _IONBF,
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
	result = phditools_output_initialize(
	          -1,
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

/* Tests the phditools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	phditools_output_copyright_fprint(
	 NULL );

	/* Test printing the copyright information
	 */
	file_stream = file_stream_open(
	               "phdi_test_tools_output.log",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	phditools_output_copyright_fprint(
	 file_stream );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "phdi_test_tools_output.log",
	               FILE_STREAM_BINARY_OPEN_READ );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	PHDI_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "phdi_test_tools_output.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "phdi_test_tools_output.log" );

	return( 0 );
}

/* Tests the phditools_output_version_fprint and phditools_output_version_detailed_fprint functions
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 * The functions should return without printing anything
	 */
	phditools_output_version_fprint(
	 NULL,
	 "phditest" );

	phditools_output_version_fprint(
	 stdout,
	 NULL );

	phditools_output_version_detailed_fprint(
	 NULL,
	 "phditest" );

	phditools_output_version_detailed_fprint(
	 stdout,
	 NULL );

	/* Test printing the version information
	 */
	file_stream = file_stream_open(
	               "phdi_test_tools_output.log",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	phditools_output_version_fprint(
	 file_stream,
	 "phditest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "phdi_test_tools_output.log",
	               FILE_STREAM_BINARY_OPEN_READ );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	PHDI_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "phditest",
	          8 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing the detailed version information
	 */
	file_stream = file_stream_open(
	               "phdi_test_tools_output.log",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	phditools_output_version_detailed_fprint(
	 file_stream,
	 "phditest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "phdi_test_tools_output.log",
	               FILE_STREAM_BINARY_OPEN_READ );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	PHDI_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "phditest",
	          8 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "phdi_test_tools_output.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "phdi_test_tools_output.log" );

	return( 0 );
}

#if defined( PHDI_TEST_FUNCTION_HOOKS ) && !defined( __BORLANDC__ )

/* Tests the phditools_output_initialize function with setvbuf failing
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_output_initialize_errors(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Setting the mode of stdout or of stderr fails
	 */
	phdi_test_setvbuf_attempts_before_fail = 0;

	result = phditools_output_initialize(
	          _IONBF,
	          &error );

	phdi_test_setvbuf_attempts_before_fail = -1;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	phdi_test_setvbuf_attempts_before_fail = 1;

	result = phditools_output_initialize(
	          _IONBF,
	          &error );

	phdi_test_setvbuf_attempts_before_fail = -1;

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
	phdi_test_setvbuf_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( PHDI_TEST_FUNCTION_HOOKS ) && !defined( __BORLANDC__ ) */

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
	 "phditools_output_initialize",
	 phdi_test_tools_output_initialize );

	PHDI_TEST_RUN(
	 "phditools_output_copyright_fprint",
	 phdi_test_tools_output_copyright_fprint );

	PHDI_TEST_RUN(
	 "phditools_output_version_fprint",
	 phdi_test_tools_output_version_fprint );

#if defined( PHDI_TEST_FUNCTION_HOOKS ) && !defined( __BORLANDC__ )

	PHDI_TEST_RUN(
	 "phditools_output_initialize errors",
	 phdi_test_tools_output_initialize_errors );

#endif /* defined( PHDI_TEST_FUNCTION_HOOKS ) && !defined( __BORLANDC__ ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
