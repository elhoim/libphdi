/*
 * Tools mount_file_entry type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_STAT_H )
#include <sys/stat.h>
#endif

#include "phdi_test_libcerror.h"
#include "phdi_test_libphdi.h"
#include "phdi_test_macros.h"
#include "phdi_test_memory.h"
#include "phdi_test_unused.h"

#include "../phditools/mount_file_entry.h"
#include "../phditools/mount_file_system.h"

#if !defined( S_IFDIR )
#define S_IFDIR 0x4000
#endif

#if !defined( S_IFREG )
#define S_IFREG 0x8000
#endif

/* Creates synthetic disk XML and sparse image files for mount_file_entry tests
 * Returns 1 if successful or 0 if not
 */
static int phdi_test_tools_mount_file_entry_create_fixture(
            void )
{
	uint8_t sparse_image[ 1024 ];

	const char *xml_data =
		"<?xml version='1.0' encoding='UTF-8'?>\n"
		"<Parallels_disk_image Version=\"1.0\">\n"
		"    <Disk_Parameters>\n"
		"        <Disk_size>4</Disk_size>\n"
		"        <Name>mount_entry_test</Name>\n"
		"    </Disk_Parameters>\n"
		"    <StorageData>\n"
		"        <Storage>\n"
		"            <Start>0</Start>\n"
		"            <End>4</End>\n"
		"            <Blocksize>2048</Blocksize>\n"
		"            <Image>\n"
		"                <GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
		"                <Type>Compressed</Type>\n"
		"                <File>phdi_test_mfe_image.hds</File>\n"
		"            </Image>\n"
		"        </Storage>\n"
		"    </StorageData>\n"
		"    <Snapshots>\n"
		"        <Shot>\n"
		"            <GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
		"            <ParentGUID>{00000000-0000-0000-0000-000000000000}</ParentGUID>\n"
		"        </Shot>\n"
		"    </Snapshots>\n"
		"</Parallels_disk_image>\n";

	FILE *file_stream   = NULL;
	void *memcpy_result = NULL;
	void *memset_result = NULL;
	size_t write_count  = 0;
	size_t xml_length   = 0;
	int result          = 0;

	memset_result = memory_set(
	                 sparse_image,
	                 0,
	                 1024 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 sparse_image,
	                 "WithoutFreeSpace",
	                 16 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint32_little_endian(
	 &( sparse_image[ 16 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( sparse_image[ 28 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( sparse_image[ 32 ] ),
	 4 );
	byte_stream_copy_from_uint64_little_endian(
	 &( sparse_image[ 36 ] ),
	 (uint64_t) 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( sparse_image[ 48 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( sparse_image[ 64 ] ),
	 1 );
	memset_result = memory_set(
	                 &( sparse_image[ 512 ] ),
	                 'M',
	                 512 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	file_stream = file_stream_open(
	               "phdi_test_mfe_fixture.xml",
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

	file_stream = file_stream_open(
	               "phdi_test_mfe_image.hds",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	write_count = file_stream_write(
	               file_stream,
	               sparse_image,
	               1024 );

	PHDI_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) 1024 );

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

/* Removes synthetic disk fixture files
 */
static void phdi_test_tools_mount_file_entry_remove_fixture(
             void )
{
	remove(
	 "phdi_test_mfe_fixture.xml" );
	remove(
	 "phdi_test_mfe_image.hds" );
}

/* Tests the mount_file_entry_initialize and mount_file_entry_free functions
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_mount_file_entry_initialize_and_free(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Initialize test
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases (with name, empty name, NULL name)
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "phdi1" ),
	          5,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          NULL,
	          0,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = mount_file_entry_initialize(
	          NULL,
	          file_system,
	          _SYSTEM_STRING( "phdi1" ),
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

	file_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "phdi1" ),
	          5,
	          NULL,
	          &error );

	file_entry = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          _SYSTEM_STRING( "phdi1" ),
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "phdi1" ),
	          (size_t) SSIZE_MAX,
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

	result = mount_file_entry_free(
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

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "phdi1" ),
		          5,
		          NULL,
		          &error );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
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
			 "file_entry",
			 file_entry );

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

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "phdi1" ),
		          5,
		          NULL,
		          &error );

		if( phdi_test_memset_attempts_before_fail != -1 )
		{
			phdi_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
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
			 "file_entry",
			 file_entry );

			PHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

	/* Clean up
	 */
	result = mount_file_system_free(
	          &file_system,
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests all mount_file_entry getters, sub entries and read operations
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_mount_file_entry_operations(
     void )
{
	system_character_t name[ 32 ];
	uint8_t buffer[ 64 ];

	libcerror_error_t *error           = NULL;
	libphdi_handle_t *phdi_handle      = NULL;
	mount_file_entry_t *nameless_entry = NULL;
	mount_file_entry_t *parent_entry   = NULL;
	mount_file_entry_t *root_entry     = NULL;
	mount_file_entry_t *sub_entry      = NULL;
	mount_file_system_t *file_system   = NULL;
	size64_t size                      = 0;
	size_t name_size                   = 0;
	ssize_t read_count                 = 0;
	uint64_t timestamp                 = 0;
	uint16_t file_mode                 = 0;
	int compare_result                 = 0;
	int number_of_sub_entries          = 0;
	int result                         = 0;

	/* Initialize file system with opened handle
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/phdi" ),
	          6,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_handle_initialize(
	          &phdi_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( WINAPI ) || defined( __MINGW32__ )
	result = libphdi_handle_open(
	          phdi_handle,
	          ".\\phdi_test_mfe_fixture.xml",
	          LIBPHDI_OPEN_READ,
	          &error );
#else
	result = libphdi_handle_open(
	          phdi_handle,
	          "./phdi_test_mfe_fixture.xml",
	          LIBPHDI_OPEN_READ,
	          &error );
#endif

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_handle_open_extent_data_files(
	          phdi_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_handle(
	          file_system,
	          phdi_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &root_entry,
	          file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &nameless_entry,
	          file_system,
	          NULL,
	          0,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test sub entries on root entry
	 */
	result = mount_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &number_of_sub_entries,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 1 );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number_of_sub_entries,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &sub_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "sub_entry",
	 sub_entry );

	/* Test get_sub_file_entry_by_index error cases
	 */
	result = mount_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &parent_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &sub_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          -1,
	          &parent_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          1,
	          &parent_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          sub_entry,
	          &number_of_sub_entries,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 0 );

#if defined( HAVE_PHDI_TEST_MEMORY )

	phdi_test_malloc_attempts_before_fail = 0;

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &parent_entry,
	          &error );

	if( phdi_test_malloc_attempts_before_fail != -1 )
	{
		phdi_test_malloc_attempts_before_fail = -1;

		if( parent_entry != NULL )
		{
			mount_file_entry_free(
			 &parent_entry,
			 NULL );
		}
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
	phdi_test_malloc_attempts_before_fail = 0;

	result = mount_file_entry_get_parent_file_entry(
	          sub_entry,
	          &parent_entry,
	          &error );

	if( phdi_test_malloc_attempts_before_fail != -1 )
	{
		phdi_test_malloc_attempts_before_fail = -1;

		if( parent_entry != NULL )
		{
			mount_file_entry_free(
			 &parent_entry,
			 NULL );
		}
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

	/* Test get_parent_file_entry on root (0) and sub_entry (1) plus errors
	 */
	result = mount_file_entry_get_parent_file_entry(
	          root_entry,
	          &parent_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_entry_get_parent_file_entry(
	          sub_entry,
	          &parent_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_entry",
	 parent_entry );

	result = mount_file_entry_get_parent_file_entry(
	          sub_entry,
	          &parent_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          &parent_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_parent_file_entry(
	          NULL,
	          &parent_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_parent_file_entry(
	          sub_entry,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test timestamps (creation, access, modification, inode_change)
	 */
	result = mount_file_entry_get_creation_time(
	          sub_entry,
	          &timestamp,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_creation_time(
	          NULL,
	          &timestamp,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          sub_entry,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          sub_entry,
	          &timestamp,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_access_time(
	          NULL,
	          &timestamp,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          sub_entry,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          sub_entry,
	          &timestamp,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_modification_time(
	          NULL,
	          &timestamp,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          sub_entry,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          sub_entry,
	          &timestamp,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_inode_change_time(
	          NULL,
	          &timestamp,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          sub_entry,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file mode
	 */
	result = mount_file_entry_get_file_mode(
	          root_entry,
	          &file_mode,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) ( S_IFDIR | 0555 ) );

	result = mount_file_entry_get_file_mode(
	          sub_entry,
	          &file_mode,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) ( S_IFREG | 0444 ) );

	result = mount_file_entry_get_file_mode(
	          NULL,
	          &file_mode,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          sub_entry,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_name_size and get_name
	 */
	result = mount_file_entry_get_name_size(
	          sub_entry,
	          &name_size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 6 );

	result = mount_file_entry_get_name_size(
	          NULL,
	          &name_size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          sub_entry,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_entry,
	          name,
	          32,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compare_result = system_string_compare(
	                  name,
	                  _SYSTEM_STRING( "phdi1" ),
	                  6 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	result = mount_file_entry_get_name(
	          NULL,
	          name,
	          32,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          nameless_entry,
	          name,
	          32,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_entry,
	          NULL,
	          32,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_entry,
	          name,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_entry,
	          name,
	          2,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_buffer_at_offset and get_size
	 */
	read_count = mount_file_entry_read_buffer_at_offset(
	              sub_entry,
	              buffer,
	              64,
	              0,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	PHDI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 (uint8_t) 'M' );

	read_count = mount_file_entry_read_buffer_at_offset(
	              NULL,
	              buffer,
	              64,
	              0,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              root_entry,
	              buffer,
	              64,
	              0,
	              &error );

	PHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          root_entry,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 0 );

	result = mount_file_entry_get_size(
	          sub_entry,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2048 );

	result = mount_file_entry_get_size(
	          NULL,
	          &size,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          root_entry,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          sub_entry,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = mount_file_entry_free(
	          &sub_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &nameless_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &root_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_handle_close(
	          phdi_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libphdi_handle_free(
	          &phdi_handle,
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
	if( parent_entry != NULL )
	{
		mount_file_entry_free(
		 &parent_entry,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( nameless_entry != NULL )
	{
		mount_file_entry_free(
		 &nameless_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		mount_file_entry_free(
		 &root_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( phdi_handle != NULL )
	{
		libphdi_handle_free(
		 &phdi_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry functions with an unexpected file system
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_mount_file_entry_file_system_errors(
     void )
{
	system_character_t name[ 16 ];

	libcdata_array_t *handles_array    = NULL;
	libcerror_error_t *error           = NULL;
	mount_file_entry_t *file_entry     = NULL;
	mount_file_entry_t *sub_file_entry = NULL;
	mount_file_system_t *file_system   = NULL;
	system_character_t *path_prefix    = NULL;
	int handle_index                   = 0;
	int number_of_sub_file_entries     = 0;
	int result                         = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/phdi" ),
	          6,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	handles_array              = file_system->handles_array;
	file_system->handles_array = NULL;

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_file_entries,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
	          &error );

	file_system->handles_array = handles_array;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	libcerror_error_free(
	 &error );

	/* A handle that is not set
	 */
	result = mount_file_system_append_handle(
	          file_system,
	          (libphdi_handle_t *) name,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_set_entry_by_index(
	          file_system->handles_array,
	          0,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	libcerror_error_free(
	 &error );

	/* A path cannot be determined without a path prefix
	 */
	result = libcdata_array_set_entry_by_index(
	          file_system->handles_array,
	          0,
	          (intptr_t *) name,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	path_prefix              = file_system->path_prefix;
	file_system->path_prefix = NULL;

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
	          &error );

	file_system->path_prefix = path_prefix;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* More handles than are supported
	 */
	for( handle_index = 1;
	     handle_index < 100;
	     handle_index++ )
	{
		result = mount_file_system_append_handle(
		          file_system,
		          (libphdi_handle_t *) name,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_file_entries,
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

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_PHDI_TEST_MEMORY )

	/* Test mount_file_entry_initialize with memcpy failing
	 */
	phdi_test_memcpy_attempts_before_fail = 0;

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "phdi1" ),
	          5,
	          NULL,
	          &error );

	if( phdi_test_memcpy_attempts_before_fail != -1 )
	{
		phdi_test_memcpy_attempts_before_fail = -1;
	}
	else
	{
		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		PHDI_TEST_ASSERT_IS_NULL(
		 "file_entry",
		 file_entry );

		libcerror_error_free(
		 &error );

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "phdi1" ),
		          5,
		          NULL,
		          &error );
	}
	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	phdi_test_memcpy_attempts_before_fail = 0;

	result = mount_file_entry_get_name(
	          file_entry,
	          name,
	          16,
	          &error );

	if( phdi_test_memcpy_attempts_before_fail != -1 )
	{
		phdi_test_memcpy_attempts_before_fail = -1;
	}
	else
	{
		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

	result = mount_file_system_free(
	          &file_system,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
#if defined( HAVE_PHDI_TEST_MEMORY )
	phdi_test_memcpy_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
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
	int created_fixture = 0;
	int result          = 0;

	PHDI_TEST_UNREFERENCED_PARAMETER( argc )
	PHDI_TEST_UNREFERENCED_PARAMETER( argv )

	result = phdi_test_tools_mount_file_entry_create_fixture();

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	created_fixture = 1;

	PHDI_TEST_RUN(
	 "mount_file_entry_initialize_and_free",
	 phdi_test_tools_mount_file_entry_initialize_and_free );

	PHDI_TEST_RUN(
	 "mount_file_entry_operations",
	 phdi_test_tools_mount_file_entry_operations );

	PHDI_TEST_RUN(
	 "mount_file_entry file system errors",
	 phdi_test_tools_mount_file_entry_file_system_errors );

	phdi_test_tools_mount_file_entry_remove_fixture();

	return( EXIT_SUCCESS );

on_error:
	if( created_fixture != 0 )
	{
		phdi_test_tools_mount_file_entry_remove_fixture();
	}
	return( EXIT_FAILURE );
}
