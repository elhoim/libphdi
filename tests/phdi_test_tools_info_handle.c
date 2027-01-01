/*
 * Tools info_handle type test program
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

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "phdi_test_getopt.h"
#include "phdi_test_libcerror.h"
#include "phdi_test_macros.h"
#include "phdi_test_memory.h"
#include "phdi_test_unused.h"

#include "../phditools/info_handle.h"

/* Creates a synthetic PHDI XML fixture file for info_handle tests
 * Returns 1 if successful or 0 if not
 */
static int phdi_test_tools_info_handle_create_fixture(
            void )
{
	const char *xml_data =
		"<?xml version='1.0' encoding='UTF-8'?>\n"
		"<Parallels_disk_image Version=\"1.0\">\n"
		"    <Disk_Parameters>\n"
		"        <Disk_size>16</Disk_size>\n"
		"        <Cylinders>1</Cylinders>\n"
		"        <Heads>1</Heads>\n"
		"        <Sectors>16</Sectors>\n"
		"        <Padding>0</Padding>\n"
		"        <Name>test_info_disk</Name>\n"
		"        <LogicSectorSize>512</LogicSectorSize>\n"
		"        <PhysicalSectorSize>4096</PhysicalSectorSize>\n"
		"    </Disk_Parameters>\n"
		"    <StorageData>\n"
		"        <Storage>\n"
		"            <Start>0</Start>\n"
		"            <End>16</End>\n"
		"            <Blocksize>2048</Blocksize>\n"
		"            <Image>\n"
		"                <GUID>{11111111-2222-3333-4444-555555555555}</GUID>\n"
		"                <Type>Compressed</Type>\n"
		"                <File>image_compressed.hds</File>\n"
		"            </Image>\n"
		"            <Image>\n"
		"                <GUID>{22222222-3333-4444-5555-666666666666}</GUID>\n"
		"                <Type>Plain</Type>\n"
		"                <File>image_plain.hds</File>\n"
		"            </Image>\n"
		"            <Image>\n"
		"                <GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
		"                <Type>Other</Type>\n"
		"                <File>image_other.hds</File>\n"
		"            </Image>\n"
		"        </Storage>\n"
		"    </StorageData>\n"
		"    <Snapshots>\n"
		"        <Shot>\n"
		"            <GUID>{11111111-2222-3333-4444-555555555555}</GUID>\n"
		"            <ParentGUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</ParentGUID>\n"
		"        </Shot>\n"
		"        <Shot>\n"
		"            <GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
		"            <ParentGUID>{00000000-0000-0000-0000-000000000000}</ParentGUID>\n"
		"        </Shot>\n"
		"    </Snapshots>\n"
		"</Parallels_disk_image>\n";

	FILE *file_stream  = NULL;
	size_t write_count = 0;
	size_t xml_length  = 0;
	int result         = 0;

	file_stream = file_stream_open(
	               "phdi_test_tools_info_handle_fixture.xml",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	xml_length = narrow_string_length(
	              xml_data );

	write_count = file_stream_write(
	               file_stream,
	               xml_data,
	               xml_length );

	PHDI_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 xml_length );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

#if defined( HAVE_PHDI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		phdi_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			PHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			PHDI_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			PHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		phdi_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( phdi_test_memset_attempts_before_fail != -1 )
		{
			phdi_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			PHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			PHDI_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			PHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = info_handle_signal_abort(
	          info_handle,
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
	result = info_handle_signal_abort(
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

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open_input, info_handle_close and
 * info_handle_image_fprint functions
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_info_handle_open_close_and_fprint(
     const system_character_t *source )
{
	FILE *file_stream               = NULL;
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	libphdi_handle_t *saved_handle  = NULL;
	int result                      = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 40;
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream = file_stream_open(
	               "phdi_test_tools_info_handle.log",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	info_handle->notify_stream = file_stream;

	/* Test open_input error cases
	 */
	result = info_handle_open_input(
	          NULL,
	          source,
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

	result = info_handle_open_input(
	          info_handle,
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

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent_info_handle_file.xml" ),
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

	/* Test close error cases
	 */
	result = info_handle_close(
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

	saved_handle              = info_handle->input_handle;
	info_handle->input_handle = NULL;

	result = info_handle_close(
	          info_handle,
	          &error );

	info_handle->input_handle = saved_handle;
	saved_handle              = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test image_fprint error cases
	 */
	result = info_handle_image_fprint(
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

	saved_handle              = info_handle->input_handle;
	info_handle->input_handle = NULL;

	result = info_handle_image_fprint(
	          info_handle,
	          &error );

	info_handle->input_handle = saved_handle;
	saved_handle              = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open_input regular case
	 */
	result = info_handle_open_input(
	          info_handle,
	          source,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test image_fprint regular case
	 */
	result = info_handle_image_fprint(
	          info_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_PHDI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		phdi_test_malloc_attempts_before_fail = test_number;

		result = info_handle_image_fprint(
		          info_handle,
		          &error );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			PHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			PHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

	/* Test close regular case
	 */
	result = info_handle_close(
	          info_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	info_handle->notify_stream = stdout;

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "phdi_test_tools_info_handle.log" );

	result = info_handle_free(
	          &info_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		if( saved_handle != NULL )
		{
			info_handle->input_handle = saved_handle;
		}
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "phdi_test_tools_info_handle.log" );

	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	system_character_t *source = NULL;
	system_integer_t option    = 0;
	int created_fixture        = 0;
	int result                 = 0;

	while( ( option = phdi_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	else
	{
		result = phdi_test_tools_info_handle_create_fixture();

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		created_fixture = 1;
#if defined( WINAPI ) || defined( __MINGW32__ )
		source          = _SYSTEM_STRING( ".\\phdi_test_tools_info_handle_fixture.xml" );
#else
		source          = _SYSTEM_STRING( "./phdi_test_tools_info_handle_fixture.xml" );
#endif
	}
	PHDI_TEST_RUN(
	 "info_handle_initialize",
	 phdi_test_tools_info_handle_initialize );

	PHDI_TEST_RUN(
	 "info_handle_free",
	 phdi_test_tools_info_handle_free );

	PHDI_TEST_RUN(
	 "info_handle_signal_abort",
	 phdi_test_tools_info_handle_signal_abort );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	PHDI_TEST_RUN_WITH_ARGS(
	 "info_handle_open_close_and_fprint",
	 phdi_test_tools_info_handle_open_close_and_fprint,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	if( created_fixture != 0 )
	{
		remove(
		 "phdi_test_tools_info_handle_fixture.xml" );
	}
	return( EXIT_SUCCESS );

on_error:
	if( created_fixture != 0 )
	{
		remove(
		 "phdi_test_tools_info_handle_fixture.xml" );
	}
	return( EXIT_FAILURE );
}
