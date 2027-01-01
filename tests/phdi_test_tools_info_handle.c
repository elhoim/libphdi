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
#include "phdi_test_rwlock.h"
#include "phdi_test_unused.h"

#include "../libphdi/libphdi_handle.h"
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

/* Tests the info_handle functions on an input handle that has not been opened
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_info_handle_not_opened(
     void )
{
	FILE *file_stream          = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )
	libphdi_io_handle_t *io_handle = NULL;
#endif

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

	result = info_handle_close(
	          info_handle,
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

	result = info_handle_image_fprint(
	          info_handle,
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

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

	/* Signalling the input handle to abort fails without an IO handle
	 */
	io_handle = ( (libphdi_internal_handle_t *) info_handle->input_handle )->io_handle;

	( (libphdi_internal_handle_t *) info_handle->input_handle )->io_handle = NULL;

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	( (libphdi_internal_handle_t *) info_handle->input_handle )->io_handle = io_handle;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "phdi_test_tools_info_handle.log" );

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
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "phdi_test_tools_info_handle.log" );

	return( 0 );
}

#if defined( HAVE_PHDI_TEST_RWLOCK )

/* Tests the info_handle_image_fprint and info_handle_free functions with the read/write locks failing
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_info_handle_lock_errors(
     const system_character_t *source )
{
	FILE *file_stream          = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int *attempts              = NULL;
	int lock_index             = 0;
	int result                 = 0;
	int test_finished          = 0;
	int test_number            = 0;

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

	result = info_handle_open_input(
	          info_handle,
	          source,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The getters used by info_handle_image_fprint grab a lock for reading or, in case of the name,
	 * for writing. The descriptors they return have locks that are destroyed
	 * lock_index: 0 = rdlock, 1 = wrlock, 2 = destroy
	 */
	for( lock_index = 0;
	     lock_index < 3;
	     lock_index++ )
	{
		if( lock_index == 0 )
		{
			attempts = &phdi_test_pthread_rwlock_rdlock_attempts_before_fail;
		}
		else if( lock_index == 1 )
		{
			attempts = &phdi_test_pthread_rwlock_wrlock_attempts_before_fail;
		}
		else
		{
			attempts = &phdi_test_pthread_rwlock_destroy_attempts_before_fail;
		}
		test_finished = 0;

		for( test_number = 0;
		     ( test_finished == 0 ) && ( test_number < 256 );
		     test_number++ )
		{
			*attempts = test_number;

			result = info_handle_image_fprint(
			          info_handle,
			          &error );

			if( *attempts != -1 )
			{
				*attempts = -1;

				test_finished = 1;

				PHDI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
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
		PHDI_TEST_ASSERT_EQUAL_INT(
		 "test_finished",
		 test_finished,
		 1 );
	}
	phdi_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = info_handle_free(
	          &info_handle,
	          &error );

	phdi_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "phdi_test_tools_info_handle.log" );

	return( 1 );

on_error:
	phdi_test_pthread_rwlock_wrlock_attempts_before_fail  = -1;
	phdi_test_pthread_rwlock_rdlock_attempts_before_fail  = -1;
	phdi_test_pthread_rwlock_destroy_attempts_before_fail = -1;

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
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "phdi_test_tools_info_handle.log" );

	return( 0 );
}

#endif /* defined( HAVE_PHDI_TEST_RWLOCK ) */

#if defined( HAVE_PHDI_TEST_MEMORY )

/* Tests the info_handle_image_fprint function with memory functions failing
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_info_handle_fprint_memory_errors(
     const system_character_t *source )
{
	FILE *file_stream          = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int function_index         = 0;
	int result                 = 0;
	int test_finished          = 0;
	int test_number            = 0;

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

	result = info_handle_open_input(
	          info_handle,
	          source,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* function_index: 0 = malloc, 1 = memcpy
	 * The function is repeated with a later call failing until no call fails
	 */
	for( function_index = 0;
	     function_index < 2;
	     function_index++ )
	{
		test_finished = 0;

		for( test_number = 0;
		     ( test_finished == 0 ) && ( test_number < 1024 );
		     test_number++ )
		{
			if( function_index == 0 )
			{
				phdi_test_malloc_attempts_before_fail = test_number;
			}
			else
			{
				phdi_test_memcpy_attempts_before_fail = test_number;
			}
			result = info_handle_image_fprint(
			          info_handle,
			          &error );

			if( ( phdi_test_malloc_attempts_before_fail != -1 )
			 || ( phdi_test_memcpy_attempts_before_fail != -1 ) )
			{
				phdi_test_malloc_attempts_before_fail = -1;
				phdi_test_memcpy_attempts_before_fail = -1;

				test_finished = 1;

				PHDI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			/* Not every failing call is an error, e.g. that of the C library
			 */
			else if( result != 1 )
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
		PHDI_TEST_ASSERT_EQUAL_INT(
		 "test_finished",
		 test_finished,
		 1 );
	}
	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "phdi_test_tools_info_handle.log" );

	return( 1 );

on_error:
	phdi_test_malloc_attempts_before_fail = -1;
	phdi_test_memcpy_attempts_before_fail = -1;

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
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "phdi_test_tools_info_handle.log" );

	return( 0 );
}

#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

/* Tests the info_handle_image_fprint function with a disk name that is not valid UTF-8
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_info_handle_fprint_invalid_name(
     void )
{
	const char *xml_data =
		"<Parallels_disk_image>\n"
		"<Disk_Parameters><Disk_size>4</Disk_size><Name>\x80</Name></Disk_Parameters>\n"
		"<StorageData><Storage><Start>0</Start><End>4</End>\n"
		"<Image><GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID><Type>Plain</Type>\n"
		"<File>plain.hds</File></Image>\n"
		"</Storage></StorageData>\n"
		"<Snapshots></Snapshots>\n"
		"</Parallels_disk_image>\n";

	FILE *file_stream          = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	size_t write_count         = 0;
	int result                 = 0;

	file_stream = file_stream_open(
	               "phdi_test_tools_info_handle_names.xml",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	write_count = file_stream_write(
	               file_stream,
	               xml_data,
	               narrow_string_length(
	                xml_data ) );

	PHDI_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 narrow_string_length(
	  xml_data ) );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream = file_stream_open(
	               "phdi_test_tools_info_handle_names.log",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	info_handle->notify_stream = file_stream;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "phdi_test_tools_info_handle_names.xml" ),
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_image_fprint(
	          info_handle,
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	remove(
	 "phdi_test_tools_info_handle_names.xml" );
	remove(
	 "phdi_test_tools_info_handle_names.log" );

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
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "phdi_test_tools_info_handle_names.xml" );
	remove(
	 "phdi_test_tools_info_handle_names.log" );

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

	PHDI_TEST_RUN(
	 "info_handle_image_fprint invalid name",
	 phdi_test_tools_info_handle_fprint_invalid_name );

#if defined( HAVE_PHDI_TEST_RWLOCK )

	PHDI_TEST_RUN_WITH_ARGS(
	 "info_handle lock errors",
	 phdi_test_tools_info_handle_lock_errors,
	 source );

#endif /* defined( HAVE_PHDI_TEST_RWLOCK ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	PHDI_TEST_RUN_WITH_ARGS(
	 "info_handle_open_close_and_fprint",
	 phdi_test_tools_info_handle_open_close_and_fprint,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	PHDI_TEST_RUN(
	 "info_handle not opened",
	 phdi_test_tools_info_handle_not_opened );

#if defined( HAVE_PHDI_TEST_MEMORY )

	PHDI_TEST_RUN_WITH_ARGS(
	 "info_handle_image_fprint memory errors",
	 phdi_test_tools_info_handle_fprint_memory_errors,
	 source );

#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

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
