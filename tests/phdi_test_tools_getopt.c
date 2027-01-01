/*
 * Tools getopt functions test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "phdi_test_macros.h"
#include "phdi_test_unused.h"

#include "../phditools/phditools_getopt.h"

/* The test options used by the tests
 */
static const phditools_option_t phdi_test_tools_getopt_options[] =
{
	{ 'X', "extended_options", "extended options to pass to sub system" },
	{ 'h', NULL, "shows this help" },
	{ 0, "source", "the source image" },
	{ 'v', NULL, NULL }
};

/* Tests the phditools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = phditools_getopt_get_options_string(
	          phdi_test_tools_getopt_options,
	          4,
	          options_string,
	          16 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	PHDI_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "X:h" ),
	                  3 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = phditools_getopt_get_options_string(
	          phdi_test_tools_getopt_options,
	          0,
	          options_string,
	          16 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = phditools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          16 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = phditools_getopt_get_options_string(
	          phdi_test_tools_getopt_options,
	          4,
	          NULL,
	          16 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = phditools_getopt_get_options_string(
	          phdi_test_tools_getopt_options,
	          4,
	          options_string,
	          0 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = phditools_getopt_get_options_string(
	          phdi_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the phditools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int compare_result  = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	phditools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	phditools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	phditools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping a text without indentation
	 */
	file_stream = file_stream_open(
	               "phdi_test_tools_getopt.log",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	phditools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "phdi_test_tools_getopt.log",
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

	compare_result = narrow_string_compare(
	                  buffer,
	                  "The quick brown fox",
	                  19 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 20 ]",
	 (uint8_t) buffer[ 20 ],
	 (uint8_t) '\n' );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	PHDI_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping a text with indentation
	 */
	file_stream = file_stream_open(
	               "phdi_test_tools_getopt.log",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	phditools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "phdi_test_tools_getopt.log",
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
	 "phdi_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "phdi_test_tools_getopt.log" );

	return( 0 );
}

/* Tests the phditools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	phditools_getopt_usage_fprint(
	 NULL,
	 "phditest",
	 "Test description",
	 phdi_test_tools_getopt_options,
	 4 );

	phditools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 phdi_test_tools_getopt_options,
	 4 );

	phditools_getopt_usage_fprint(
	 stdout,
	 "phditest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing usage information without description
	 */
	file_stream = file_stream_open(
	               "phdi_test_tools_getopt.log",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	phditools_getopt_usage_fprint(
	 file_stream,
	 "phditest",
	 NULL,
	 phdi_test_tools_getopt_options,
	 4 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing usage information
	 */
	file_stream = file_stream_open(
	               "phdi_test_tools_getopt.log",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	phditools_getopt_usage_fprint(
	 file_stream,
	 "phditest",
	 "Test description",
	 phdi_test_tools_getopt_options,
	 4 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "phdi_test_tools_getopt.log",
	               FILE_STREAM_BINARY_OPEN_READ );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	PHDI_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 buffer,
	                 "phditest",
	                 read_count );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "phdi_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "phdi_test_tools_getopt.log" );

	return( 0 );
}

/* Tests the phditools getopt functions with values at the limits
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_getopt_limits(
     void )
{
	system_character_t options_string[ 4 ];
	char buffer[ 2048 ];

	static const phditools_option_t long_options[] =
	{
		{ 'a', "first_argument_with_a_very_long_name", "first option" },
		{ 'b', "second_argument_with_a_very_long_name", "second option" },
		{ 'c', NULL, "third option" },
		{ 0, "a_positional_argument_with_a_name_that_is_longer_than_a_line_of_eighty_characters_of_the_usage", "source" }
	};

	FILE *file_stream          = NULL;
	char *search_result        = NULL;
	size_t options_string_size = 0;
	size_t read_count          = 0;
	int result                 = 0;

	/* Nothing is written past the end of an options string that is too small, which needs 4 characters
	 */
	for( options_string_size = 1;
	     options_string_size < 4;
	     options_string_size++ )
	{
		options_string[ options_string_size ] = (system_character_t) 'z';

		result = phditools_getopt_get_options_string(
		          phdi_test_tools_getopt_options,
		          4,
		          options_string,
		          options_string_size );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "options_string[ options_string_size ]",
		 (int) options_string[ options_string_size ],
		 (int) 'z' );
	}
	file_stream = file_stream_open(
	               "phdi_test_tools_getopt_limits.log",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	/* Nothing is printed for an unsupported line length or start index
	 */
	phditools_getopt_wrapped_fprint(
	 file_stream,
	 0,
	 0,
	 "",
	 "ignored",
	 7 );

	phditools_getopt_wrapped_fprint(
	 file_stream,
	 10,
	 -1,
	 "",
	 "ignored",
	 7 );

	phditools_getopt_wrapped_fprint(
	 file_stream,
	 10,
	 10,
	 "",
	 "ignored",
	 7 );

	/* The usage is wrapped if the options do not fit on a line
	 */
	phditools_getopt_usage_fprint(
	 file_stream,
	 "phditest",
	 NULL,
	 long_options,
	 4 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "phdi_test_tools_getopt_limits.log",
	               FILE_STREAM_BINARY_OPEN_READ );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	buffer[ read_count ] = 0;

	result = narrow_string_compare(
	          buffer,
	          "Usage: phditest [ -a first_argument_with_a_very_long_name ]\n                [ -b ",
	          81 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "]\n                [ -c ]",
	                 read_count );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "\n                a_positional_argument",
	                 read_count );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "phdi_test_tools_getopt_limits.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "phdi_test_tools_getopt_limits.log" );

	return( 0 );
}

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
	 "phditools_getopt_get_options_string",
	 phdi_test_tools_getopt_get_options_string );

	PHDI_TEST_RUN(
	 "phditools_getopt_wrapped_fprint",
	 phdi_test_tools_getopt_wrapped_fprint );

	PHDI_TEST_RUN(
	 "phditools_getopt_usage_fprint",
	 phdi_test_tools_getopt_usage_fprint );

	PHDI_TEST_RUN(
	 "phditools_getopt limits",
	 phdi_test_tools_getopt_limits );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
