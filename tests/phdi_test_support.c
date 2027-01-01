/*
 * Library support functions test program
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "phdi_test_functions.h"
#include "phdi_test_getopt.h"
#include "phdi_test_libbfio.h"
#include "phdi_test_libcerror.h"
#include "phdi_test_libphdi.h"
#include "phdi_test_macros.h"
#include "phdi_test_memory.h"
#include "phdi_test_unused.h"

#if !defined( LIBPHDI_HAVE_BFIO )

LIBPHDI_EXTERN \
int libphdi_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

#endif /* !defined( LIBPHDI_HAVE_BFIO ) */

/* Tests the libphdi_get_version function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_get_version(
     void )
{
	const char *version_string = NULL;
	int result                 = 0;

	version_string = libphdi_get_version();

	result = narrow_string_compare(
	          version_string,
	          LIBPHDI_VERSION_STRING,
	          9 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libphdi_get_access_flags_read function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_get_access_flags_read(
     void )
{
	int access_flags = 0;

	access_flags = libphdi_get_access_flags_read();

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBPHDI_ACCESS_FLAG_READ );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libphdi_get_access_flags_read_write function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_get_access_flags_read_write(
     void )
{
	int access_flags = 0;

	access_flags = libphdi_get_access_flags_read_write();

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 (LIBPHDI_ACCESS_FLAG_READ | LIBPHDI_ACCESS_FLAG_WRITE) );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libphdi_get_access_flags_write function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_get_access_flags_write(
     void )
{
	int access_flags = 0;

	access_flags = libphdi_get_access_flags_write();

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBPHDI_ACCESS_FLAG_WRITE );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libphdi_get_codepage function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_get_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int result               = 0;

	result = libphdi_get_codepage(
	          &codepage,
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
	result = libphdi_get_codepage(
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

/* Tests the libphdi_set_codepage function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_set_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libphdi_set_codepage(
	          0,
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
	result = libphdi_set_codepage(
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

/* Tests the libphdi_check_file_signature function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_check_file_signature(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
		/* Initialize test
		 */
		result = phdi_test_get_narrow_source(
		          source,
		          narrow_source,
		          256,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check file signature
		 */
		result = libphdi_check_file_signature(
		          narrow_source,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libphdi_check_file_signature(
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

	result = libphdi_check_file_signature(
	          "",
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

	result = libphdi_check_file_signature(
	          "nonexistent_phdi_test_file.xml",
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

	if( source != NULL )
	{
#if defined( HAVE_PHDI_TEST_MEMORY )

		/* Test libphdi_check_file_signature with malloc failing in libbfio_file_initialize
		 */
		phdi_test_malloc_attempts_before_fail = 0;

		result = libphdi_check_file_signature(
		          narrow_source,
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
#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libphdi_check_file_signature_wide function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_check_file_signature_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
		/* Initialize test
		 */
		result = phdi_test_get_wide_source(
		          source,
		          wide_source,
		          256,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check file signature
		 */
		result = libphdi_check_file_signature_wide(
		          wide_source,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libphdi_check_file_signature_wide(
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

	result = libphdi_check_file_signature_wide(
	          L"",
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

	result = libphdi_check_file_signature_wide(
	          L"nonexistent_phdi_test_file.xml",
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

	if( source != NULL )
	{
#if defined( HAVE_PHDI_TEST_MEMORY )

		/* Test libphdi_check_file_signature_wide with malloc failing in libbfio_file_initialize
		 */
		phdi_test_malloc_attempts_before_fail = 0;

		result = libphdi_check_file_signature_wide(
		          wide_source,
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
#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libphdi_check_file_signature_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_check_file_signature_file_io_handle(
     const system_character_t *source )
{
	uint8_t empty_block[ 8192 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	void *memcpy_result              = NULL;
	void *memset_result              = NULL;
	size_t source_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 empty_block,
	                 0,
	                 sizeof( uint8_t ) * 8192 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	if( source != NULL )
	{
		/* Initialize test
		 */
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		source_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#endif
		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_open(
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check file signature
		 */
		result = libphdi_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libphdi_check_file_signature_file_io_handle(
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
	if( source != NULL )
	{
		result = libbfio_handle_close(
		          file_io_handle,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		PHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test check file signature with data too small
	 */
	result = phdi_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_check_file_signature_file_io_handle(
	          file_io_handle,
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

	result = phdi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check file signature with empty block
	 */
	result = phdi_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 8192,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = phdi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check file signature with WithoutFreeSpace header
	 */
	memcpy_result = memory_copy(
	                 empty_block,
	                 "WithoutFreeSpace",
	                 16 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = phdi_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 64,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = phdi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test check file signature with WithouFreSpacExt header
	 */
	memcpy_result = memory_copy(
	                 empty_block,
	                 "WithouFreSpacExt",
	                 16 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = phdi_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 64,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = phdi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test check file signature with XML footer
	 */
	memset_result = memory_set(
	                 empty_block,
	                 ' ',
	                 64 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 &( empty_block[ 40 ] ),
	                 "</Parallels_disk_image>\n",
	                 24 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = phdi_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 64,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = phdi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Creates a synthetic PHDI XML fixture file for signature testing
 * Returns 1 if successful or 0 if not
 */
static int phdi_test_support_create_synthetic_fixture(
            void )
{
	const char *xml_data =
		"<?xml version='1.0' encoding='UTF-8'?>\n"
		"<Parallels_disk_image Version=\"1.0\">\n"
		"</Parallels_disk_image>\n";

	FILE *file_stream    = NULL;
	size_t write_count   = 0;
	size_t xml_length    = 0;
	int result           = 0;

	file_stream = file_stream_open(
	               "phdi_test_support_fixture.xml",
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

#if defined( HAVE_PHDI_TEST_MEMORY )

/* Tests the libphdi_check_file_signature functions with memory allocations failing
 * Returns 1 if successful or 0 if not
 */
int phdi_test_check_file_signature_memory_errors(
     void )
{
	libcerror_error_t *error = NULL;
	int function_index       = 0;
	int result               = 0;
	int test_finished        = 0;
	int test_number          = 0;

	/* function_index: 0 = narrow filename, 1 = wide filename
	 */
	for( function_index = 0;
	     function_index < 2;
	     function_index++ )
	{
#if !defined( HAVE_WIDE_CHARACTER_TYPE )
		if( function_index == 1 )
		{
			continue;
		}
#endif
		/* The function is repeated with a later allocation failing until no allocation fails
		 */
		test_finished = 0;

		for( test_number = 0;
		     ( test_finished == 0 ) && ( test_number < 64 );
		     test_number++ )
		{
			phdi_test_malloc_attempts_before_fail = test_number;

#if defined( HAVE_WIDE_CHARACTER_TYPE )
			if( function_index == 1 )
			{
				result = libphdi_check_file_signature_wide(
				          L"phdi_test_support_fixture.xml",
				          &error );
			}
			else
#endif
			{
				result = libphdi_check_file_signature(
				          "phdi_test_support_fixture.xml",
				          &error );
			}
			if( phdi_test_malloc_attempts_before_fail != -1 )
			{
				phdi_test_malloc_attempts_before_fail = -1;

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
	return( 1 );

on_error:
	phdi_test_malloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

/* The values of a file IO handle of which functions fail
 */
typedef struct phdi_test_support_io_handle phdi_test_support_io_handle_t;

struct phdi_test_support_io_handle
{
	/* The function that fails: 0 = is open, 1 = read of the footer, 2 = close, 3 = none
	 */
	int failing_function;

	/* The number of reads
	 */
	int number_of_reads;

	/* Value to indicate the handle is open
	 */
	int is_open;
};

/* Opens the file IO handle
 * Returns 1 if successful
 */
static int phdi_test_support_io_handle_open(
            intptr_t *io_handle,
            int access_flags PHDI_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error PHDI_TEST_ATTRIBUTE_UNUSED )
{
	PHDI_TEST_UNREFERENCED_PARAMETER( access_flags )
	PHDI_TEST_UNREFERENCED_PARAMETER( error )

	( (phdi_test_support_io_handle_t *) io_handle )->is_open = 1;

	return( 1 );
}

/* Closes the file IO handle
 * Returns 0 if successful or -1 on error
 */
static int phdi_test_support_io_handle_close(
            intptr_t *io_handle,
            libcerror_error_t **error )
{
	( (phdi_test_support_io_handle_t *) io_handle )->is_open = 0;

	if( ( (phdi_test_support_io_handle_t *) io_handle )->failing_function == 2 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "unable to close." );

		return( -1 );
	}
	return( 0 );
}

/* Reads from the file IO handle
 * Returns the number of bytes read or -1 on error
 */
static ssize_t phdi_test_support_io_handle_read(
                intptr_t *io_handle,
                uint8_t *buffer,
                size_t size,
                libcerror_error_t **error )
{
	( (phdi_test_support_io_handle_t *) io_handle )->number_of_reads += 1;

	if( ( ( (phdi_test_support_io_handle_t *) io_handle )->failing_function == 1 )
	 && ( ( (phdi_test_support_io_handle_t *) io_handle )->number_of_reads > 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_READ_FAILED,
		 "unable to read." );

		return( -1 );
	}
	if( memory_set(
	     buffer,
	     0,
	     size ) == NULL )
	{
		return( -1 );
	}
	return( (ssize_t) size );
}

/* Seeks an offset in the file IO handle
 * Returns the offset if successful
 */
static off64_t phdi_test_support_io_handle_seek_offset(
                intptr_t *io_handle PHDI_TEST_ATTRIBUTE_UNUSED,
                off64_t offset,
                int whence,
                libcerror_error_t **error PHDI_TEST_ATTRIBUTE_UNUSED )
{
	PHDI_TEST_UNREFERENCED_PARAMETER( io_handle )
	PHDI_TEST_UNREFERENCED_PARAMETER( error )

	if( whence == SEEK_END )
	{
		offset += 512;
	}
	return( offset );
}

/* Determines if the file IO handle is open
 * Returns 1 if open, 0 if not or -1 on error
 */
static int phdi_test_support_io_handle_is_open(
            intptr_t *io_handle,
            libcerror_error_t **error )
{
	if( ( (phdi_test_support_io_handle_t *) io_handle )->failing_function == 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "unable to determine if open." );

		return( -1 );
	}
	return( ( (phdi_test_support_io_handle_t *) io_handle )->is_open );
}

/* Retrieves the size of the file IO handle
 * Returns 1 if successful
 */
static int phdi_test_support_io_handle_get_size(
            intptr_t *io_handle PHDI_TEST_ATTRIBUTE_UNUSED,
            size64_t *size,
            libcerror_error_t **error PHDI_TEST_ATTRIBUTE_UNUSED )
{
	PHDI_TEST_UNREFERENCED_PARAMETER( io_handle )
	PHDI_TEST_UNREFERENCED_PARAMETER( error )

	*size = 512;

	return( 1 );
}

/* Tests the libphdi_check_file_signature_file_io_handle function with failing file IO handles
 * and data that is too small to contain the signatures
 * Returns 1 if successful or 0 if not
 */
int phdi_test_check_file_signature_file_io_handle_errors(
     void )
{
	uint8_t data[ 20 ] = { 0 };

	phdi_test_support_io_handle_t io_handle;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int case_index                   = 0;
	int result                       = 0;

	/* case_index: 0 to 2 = failing function, 3 = less than 16 bytes, 4 = less than 24 bytes
	 */
	for( case_index = 0;
	     case_index < 5;
	     case_index++ )
	{
		if( case_index < 3 )
		{
			io_handle.failing_function = case_index;
			io_handle.number_of_reads  = 0;
			io_handle.is_open          = 0;

			result = libbfio_handle_initialize(
			          &file_io_handle,
			          (intptr_t *) &io_handle,
			          NULL,
			          NULL,
			          &phdi_test_support_io_handle_open,
			          &phdi_test_support_io_handle_close,
			          &phdi_test_support_io_handle_read,
			          NULL,
			          &phdi_test_support_io_handle_seek_offset,
			          NULL,
			          &phdi_test_support_io_handle_is_open,
			          &phdi_test_support_io_handle_get_size,
			          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
			          &error );
		}
		else
		{
			result = phdi_test_open_file_io_handle(
			          &file_io_handle,
			          data,
			          ( case_index == 3 ) ? 8 : 20,
			          &error );
		}
		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libphdi_check_file_signature_file_io_handle(
		          file_io_handle,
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

		/* Let close succeed when the file IO handle is freed
		 */
		io_handle.failing_function = 3;

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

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
	system_character_t *source    = NULL;
	system_integer_t option       = 0;
	int created_synthetic_fixture = 0;
	int result                    = 0;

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
		result = phdi_test_support_create_synthetic_fixture();

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		created_synthetic_fixture = 1;
		source                    = _SYSTEM_STRING( "phdi_test_support_fixture.xml" );
	}
	PHDI_TEST_RUN(
	 "libphdi_get_version",
	 phdi_test_get_version );

	PHDI_TEST_RUN(
	 "libphdi_get_access_flags_read",
	 phdi_test_get_access_flags_read );

	PHDI_TEST_RUN(
	 "libphdi_get_access_flags_read_write",
	 phdi_test_get_access_flags_read_write );

	PHDI_TEST_RUN(
	 "libphdi_get_access_flags_write",
	 phdi_test_get_access_flags_write );

	PHDI_TEST_RUN(
	 "libphdi_get_codepage",
	 phdi_test_get_codepage );

	PHDI_TEST_RUN(
	 "libphdi_set_codepage",
	 phdi_test_set_codepage );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_check_file_signature",
	 phdi_test_check_file_signature,
	 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_check_file_signature_wide",
	 phdi_test_check_file_signature_wide,
	 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	PHDI_TEST_RUN_WITH_ARGS(
	 "libphdi_check_file_signature_file_io_handle",
	 phdi_test_check_file_signature_file_io_handle,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

#if defined( HAVE_PHDI_TEST_MEMORY )

	if( created_synthetic_fixture != 0 )
	{
		PHDI_TEST_RUN(
		 "libphdi_check_file_signature memory errors",
		 phdi_test_check_file_signature_memory_errors );
	}
#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

	PHDI_TEST_RUN(
	 "libphdi_check_file_signature_file_io_handle errors",
	 phdi_test_check_file_signature_file_io_handle_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

	if( created_synthetic_fixture != 0 )
	{
		remove(
		 "phdi_test_support_fixture.xml" );
	}
	return( EXIT_SUCCESS );

on_error:
	if( created_synthetic_fixture != 0 )
	{
		remove(
		 "phdi_test_support_fixture.xml" );
	}
	return( EXIT_FAILURE );
}

