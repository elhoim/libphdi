/*
 * Tools mount_fuse type test program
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

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "phdi_test_libcdata.h"
#include "phdi_test_libcerror.h"
#include "phdi_test_libphdi.h"
#include "phdi_test_macros.h"
#include "phdi_test_memory.h"
#include "phdi_test_unused.h"

#include "../phditools/mount_file_entry.h"
#include "../phditools/mount_file_system.h"
#include "../phditools/mount_fuse.h"
#include "../phditools/mount_handle.h"

/* The mount handle used by the mount fuse functions, which is defined by phdimount
 */
mount_handle_t *phdimount_mount_handle = NULL;

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ )

#define PHDI_TEST_TOOLS_MOUNT_FUSE	1

#endif

#if defined( PHDI_TEST_TOOLS_MOUNT_FUSE )

/* The values passed to the directory filler
 */
typedef struct phdi_test_tools_mount_fuse_directory phdi_test_tools_mount_fuse_directory_t;

struct phdi_test_tools_mount_fuse_directory
{
	/* The number of entries
	 */
	int number_of_entries;

	/* The entry at which the filler indicates the buffer is full
	 */
	int full_at_entry;

	/* The names of the entries
	 */
	char names[ 4 ][ 16 ];

	/* The sizes of the entries
	 */
	uint64_t sizes[ 4 ];
};

/* Fills a directory entry
 * Returns 0 if successful or 1 if the buffer is full
 */
#if defined( HAVE_LIBFUSE3 )
int phdi_test_tools_mount_fuse_filler(
     void *buffer,
     const char *name,
     const mount_fuse_stat_t *stat_info,
     off_t offset PHDI_TEST_ATTRIBUTE_UNUSED,
     enum fuse_fill_dir_flags flags PHDI_TEST_ATTRIBUTE_UNUSED )
#else
int phdi_test_tools_mount_fuse_filler(
     void *buffer,
     const char *name,
     const mount_fuse_stat_t *stat_info,
     off_t offset PHDI_TEST_ATTRIBUTE_UNUSED )
#endif
{
	phdi_test_tools_mount_fuse_directory_t *directory = NULL;
	size_t name_length                                = 0;

	PHDI_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	PHDI_TEST_UNREFERENCED_PARAMETER( flags )
#endif
	directory = (phdi_test_tools_mount_fuse_directory_t *) buffer;

	if( ( directory->number_of_entries == directory->full_at_entry )
	 || ( directory->number_of_entries >= 4 ) )
	{
		return( 1 );
	}
	name_length = narrow_string_length(
	               name );

	if( name_length >= 16 )
	{
		return( 1 );
	}
	if( memory_copy(
	     directory->names[ directory->number_of_entries ],
	     name,
	     name_length + 1 ) == NULL )
	{
		return( 1 );
	}
	directory->sizes[ directory->number_of_entries ] = (uint64_t) stat_info->st_size;

	directory->number_of_entries += 1;

	return( 0 );
}

/* Calls mount_fuse_getattr, of which the arguments depend on the version of FUSE
 * Returns the result of the function
 */
static int phdi_test_tools_mount_fuse_getattr(
            const char *path,
            mount_fuse_stat_t *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Calls mount_fuse_readdir, of which the arguments depend on the version of FUSE
 * Returns the result of the function
 */
static int phdi_test_tools_mount_fuse_readdir(
            const char *path,
            phdi_test_tools_mount_fuse_directory_t *directory,
            struct fuse_file_info *file_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         directory,
	         &phdi_test_tools_mount_fuse_filler,
	         0,
	         file_info,
	         0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         directory,
	         &phdi_test_tools_mount_fuse_filler,
	         0,
	         file_info ) );
#endif
}

/* Creates synthetic disk XML and sparse image files for mount_fuse tests
 * Returns 1 if successful or 0 if not
 */
static int phdi_test_tools_mount_fuse_create_fixture(
            void )
{
	uint8_t sparse_image[ 1024 ];

	const char *xml_data =
		"<?xml version='1.0' encoding='UTF-8'?>\n"
		"<Parallels_disk_image Version=\"1.0\">\n"
		"    <Disk_Parameters>\n"
		"        <Disk_size>4</Disk_size>\n"
		"        <Name>mount_fuse_test</Name>\n"
		"    </Disk_Parameters>\n"
		"    <StorageData>\n"
		"        <Storage>\n"
		"            <Start>0</Start>\n"
		"            <End>4</End>\n"
		"            <Blocksize>2048</Blocksize>\n"
		"            <Image>\n"
		"                <GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID>\n"
		"                <Type>Compressed</Type>\n"
		"                <File>phdi_test_mfuse_image.hds</File>\n"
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
	                 'H',
	                 512 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	file_stream = file_stream_open(
	               "phdi_test_mfuse_fixture.xml",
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
	               "phdi_test_mfuse_image.hds",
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
static void phdi_test_tools_mount_fuse_remove_fixture(
             void )
{
	remove(
	 "phdi_test_mfuse_fixture.xml" );
	remove(
	 "phdi_test_mfuse_image.hds" );
}

/* Tests the mount_fuse_set_stat_info and mount_fuse_filldir functions
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_mount_fuse_set_stat_info(
     void )
{
	phdi_test_tools_mount_fuse_directory_t directory;
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          0x8000 | 0444,
	          (int64_t) 1000000000,
	          (int64_t) 2000000000,
	          (int64_t) 3000000000UL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "stat_info.st_size",
	 (uint64_t) stat_info.st_size,
	 (uint64_t) 1234 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_atime",
	 (int) stat_info.st_atime,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_ctime",
	 (int) stat_info.st_ctime,
	 2 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mtime",
	 (int) stat_info.st_mtime,
	 3 );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          0x4000 | 0555,
	          0,
	          0,
	          0,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0,
	          0,
	          0,
	          0,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0,
	          0,
	          0,
	          0,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	directory.number_of_entries = 0;
	directory.full_at_entry     = -1;

	result = mount_fuse_filldir(
	          &directory,
	          NULL,
	          ".",
	          &stat_info,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_PHDI_TEST_MEMORY )

	phdi_test_memset_attempts_before_fail = 0;

	result = mount_fuse_filldir(
	          &directory,
	          &phdi_test_tools_mount_fuse_filler,
	          ".",
	          &stat_info,
	          NULL,
	          &error );

	if( phdi_test_memset_attempts_before_fail != -1 )
	{
		phdi_test_memset_attempts_before_fail = -1;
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
#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

	return( 1 );

on_error:
#if defined( HAVE_PHDI_TEST_MEMORY )
	phdi_test_memset_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount fuse operations
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_mount_fuse_operations(
     void )
{
	phdi_test_tools_mount_fuse_directory_t directory;
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;
	char buffer[ 16 ];

	libcerror_error_t *error              = NULL;
	libphdi_handle_t *phdi_handle         = NULL;
	mount_file_system_t *file_system      = NULL;
	mount_handle_t *too_many_mount_handle = NULL;
	void *memset_result                   = NULL;
	int entry_index                       = 0;
	int result                            = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int test_finished                     = 0;
	int test_number                       = 0;
#endif

	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( struct fuse_file_info ) );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Without a mount handle there are no file entries
	 */
	result = phdi_test_tools_mount_fuse_getattr(
	          "/",
	          &stat_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_open(
	          "/phdi1",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_handle_initialize(
	          &phdimount_mount_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          phdimount_mount_handle,
	          _SYSTEM_STRING( "/phdi" ),
	          6,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          phdimount_mount_handle,
	          _SYSTEM_STRING( "phdi_test_mfuse_fixture.xml" ),
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_fuse_getattr
	 */
	result = phdi_test_tools_mount_fuse_getattr(
	          "/phdi1",
	          &stat_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "stat_info.st_size",
	 (uint64_t) stat_info.st_size,
	 (uint64_t) 2048 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) stat_info.st_mode,
	 ( 0x8000 | 0444 ) );

	result = phdi_test_tools_mount_fuse_getattr(
	          "/",
	          &stat_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) stat_info.st_mode,
	 ( 0x4000 | 0555 ) );

	result = phdi_test_tools_mount_fuse_getattr(
	          "/phdi9",
	          &stat_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = phdi_test_tools_mount_fuse_getattr(
	          "/other",
	          &stat_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = phdi_test_tools_mount_fuse_getattr(
	          NULL,
	          &stat_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = phdi_test_tools_mount_fuse_getattr(
	          "/",
	          NULL );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_open, mount_fuse_read and mount_fuse_release
	 */
	result = mount_fuse_open(
	          NULL,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/phdi1",
	          NULL );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/phdi1",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          "/phdi1",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_open(
	          "/phdi1",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/phdi1",
	          buffer,
	          16,
	          0,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 16 );

	result = memory_compare(
	          buffer,
	          "HHHHHHHHHHHHHHHH",
	          16 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          "/phdi1",
	          buffer,
	          16,
	          -1,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_read(
	          NULL,
	          buffer,
	          16,
	          0,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/phdi1",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/phdi1",
	          buffer,
	          16,
	          0,
	          NULL );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/phdi1",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_read(
	          "/phdi1",
	          buffer,
	          16,
	          0,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          NULL,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/phdi1",
	          NULL );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_opendir, mount_fuse_readdir and mount_fuse_releasedir
	 */
	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	directory.number_of_entries = 0;
	directory.full_at_entry     = -1;

	result = phdi_test_tools_mount_fuse_readdir(
	          "/",
	          &directory,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 3 );

	result = narrow_string_compare(
	          directory.names[ 2 ],
	          "phdi1",
	          6 );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PHDI_TEST_ASSERT_EQUAL_UINT64(
	 "directory.sizes[ 2 ]",
	 directory.sizes[ 2 ],
	 (uint64_t) 2048 );

	/* The directory buffer is full at the first, second or third entry
	 */
	for( entry_index = 0;
	     entry_index < 3;
	     entry_index++ )
	{
		directory.number_of_entries = 0;
		directory.full_at_entry     = entry_index;

		result = phdi_test_tools_mount_fuse_readdir(
		          "/",
		          &directory,
		          &file_info );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	directory.full_at_entry = -1;

	result = phdi_test_tools_mount_fuse_readdir(
	          NULL,
	          &directory,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = phdi_test_tools_mount_fuse_readdir(
	          "/",
	          &directory,
	          NULL );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* A directory that has not been opened cannot be read
	 */
	result = phdi_test_tools_mount_fuse_readdir(
	          "/",
	          &directory,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_PHDI_TEST_MEMORY )

	/* Every operation is repeated with a later allocation failing until no allocation fails
	 */
	for( test_number = 0;
	     ( test_finished == 0 ) && ( test_number < 64 );
	     test_number++ )
	{
		/* The failing function does not set errno, which is used as the result
		 */
		directory.number_of_entries           = 0;
		errno                                 = ENOMEM;
		phdi_test_malloc_attempts_before_fail = test_number;

		result = phdi_test_tools_mount_fuse_readdir(
		          "/",
		          &directory,
		          &file_info );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			test_finished = 1;

			PHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			PHDI_TEST_ASSERT_NOT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
	PHDI_TEST_ASSERT_EQUAL_INT(
	 "test_finished",
	 test_finished,
	 1 );

	test_finished = 0;

	for( test_number = 0;
	     ( test_finished == 0 ) && ( test_number < 64 );
	     test_number++ )
	{
		errno                                 = ENOMEM;
		phdi_test_malloc_attempts_before_fail = test_number;

		result = phdi_test_tools_mount_fuse_getattr(
		          "/phdi1",
		          &stat_info );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			test_finished = 1;

			PHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			PHDI_TEST_ASSERT_NOT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
	PHDI_TEST_ASSERT_EQUAL_INT(
	 "test_finished",
	 test_finished,
	 1 );

	errno                                 = ENOMEM;
	phdi_test_memset_attempts_before_fail = 0;

	result = phdi_test_tools_mount_fuse_getattr(
	          "/",
	          &stat_info );

	if( phdi_test_memset_attempts_before_fail != -1 )
	{
		phdi_test_memset_attempts_before_fail = -1;
	}
	else
	{
		PHDI_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

	/* The values of a handle that has not been opened cannot be retrieved
	 */
	result = libphdi_handle_initialize(
	          &phdi_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_handle(
	          phdimount_mount_handle->file_system,
	          phdi_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = phdi_test_tools_mount_fuse_getattr(
	          "/phdi2",
	          &stat_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	directory.number_of_entries = 0;

	result = phdi_test_tools_mount_fuse_readdir(
	          "/",
	          &directory,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Remove the handle that has not been opened from the file system
	 */
	result = libcdata_array_resize(
	          phdimount_mount_handle->file_system->handles_array,
	          1,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libphdi_handle_free,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	phdi_handle = NULL;

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* A directory cannot be read with more handles than are supported
	 */
	result = mount_handle_initialize(
	          &too_many_mount_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( entry_index = 0;
	     entry_index < 100;
	     entry_index++ )
	{
		result = mount_file_system_append_handle(
		          too_many_mount_handle->file_system,
		          (libphdi_handle_t *) &file_info,
		          &error );

		PHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* The opened file entry refers to the file system of the mount handle
	 */
	file_system = phdimount_mount_handle->file_system;

	( (mount_file_entry_t *) file_info.fh )->file_system = too_many_mount_handle->file_system;

	directory.number_of_entries = 0;
	directory.full_at_entry     = -1;

	result = phdi_test_tools_mount_fuse_readdir(
	          "/",
	          &directory,
	          &file_info );

	( (mount_file_entry_t *) file_info.fh )->file_system = file_system;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &too_many_mount_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The mount handle is not freed if it cannot be closed
	 */
	file_system                         = phdimount_mount_handle->file_system;
	phdimount_mount_handle->file_system = NULL;

	mount_fuse_destroy(
	 NULL );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "phdimount_mount_handle",
	 phdimount_mount_handle );

	phdimount_mount_handle->file_system = file_system;

	mount_fuse_destroy(
	 NULL );

	PHDI_TEST_ASSERT_IS_NULL(
	 "phdimount_mount_handle",
	 phdimount_mount_handle );

	/* Without a mount handle there is nothing to destroy
	 */
	mount_fuse_destroy(
	 NULL );

	return( 1 );

on_error:
#if defined( HAVE_PHDI_TEST_MEMORY )
	phdi_test_malloc_attempts_before_fail = -1;
	phdi_test_memset_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( phdi_handle != NULL )
	{
		libphdi_handle_free(
		 &phdi_handle,
		 NULL );
	}
	if( too_many_mount_handle != NULL )
	{
		mount_handle_free(
		 &too_many_mount_handle,
		 NULL );
	}
	if( ( memset_result != NULL )
	 && ( file_info.fh != 0 ) )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	if( phdimount_mount_handle != NULL )
	{
		mount_handle_free(
		 &phdimount_mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount fuse functions on an image file and on a disk with a size that does not
 * fit in the stat information
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_mount_fuse_limits(
     void )
{
	phdi_test_tools_mount_fuse_directory_t directory;
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;

	const char *xml_data =
		"<Parallels_disk_image>\n"
		"<Disk_Parameters><Disk_size>36028797018963967</Disk_size></Disk_Parameters>\n"
		"<StorageData><Storage><Start>0</Start><End>4</End>\n"
		"<Image><GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID><Type>Compressed</Type>\n"
		"<File>phdi_test_mfuse_image.hds</File></Image>\n"
		"</Storage></StorageData>\n"
		"<Snapshots><Shot><GUID>{5fbaabe3-6958-40ff-92a7-860e329aab41}</GUID></Shot></Snapshots>\n"
		"</Parallels_disk_image>\n";

	libcerror_error_t *error = NULL;
	FILE *file_stream        = NULL;
	void *memset_result      = NULL;
	size_t write_count       = 0;
	int result               = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int test_finished        = 0;
	int test_number          = 0;
#endif

	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( struct fuse_file_info ) );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	file_stream = file_stream_open(
	               "phdi_test_mfuse_large.xml",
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

	result = mount_handle_initialize(
	          &phdimount_mount_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          phdimount_mount_handle,
	          _SYSTEM_STRING( "/phdi" ),
	          6,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          phdimount_mount_handle,
	          _SYSTEM_STRING( "phdi_test_mfuse_large.xml" ),
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = phdi_test_tools_mount_fuse_getattr(
	          "/phdi1",
	          &stat_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	directory.number_of_entries = 0;
	directory.full_at_entry     = -1;

	result = phdi_test_tools_mount_fuse_readdir(
	          "/",
	          &directory,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	mount_fuse_destroy(
	 NULL );

	/* Read the directory of an image file entry, which has the root as its parent
	 */
	result = mount_handle_initialize(
	          &phdimount_mount_handle,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          phdimount_mount_handle,
	          _SYSTEM_STRING( "/phdi" ),
	          6,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          phdimount_mount_handle,
	          _SYSTEM_STRING( "phdi_test_mfuse_fixture.xml" ),
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_fuse_opendir(
	          "/phdi1",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* The directory buffer is full at the parent entry
	 */
	directory.number_of_entries = 0;
	directory.full_at_entry     = 1;

	result = phdi_test_tools_mount_fuse_readdir(
	          "/phdi1",
	          &directory,
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	directory.full_at_entry = -1;

#if defined( HAVE_PHDI_TEST_MEMORY )

	for( test_number = 0;
	     ( test_finished == 0 ) && ( test_number < 64 );
	     test_number++ )
	{
		directory.number_of_entries           = 0;
		errno                                 = ENOMEM;
		phdi_test_malloc_attempts_before_fail = test_number;

		result = phdi_test_tools_mount_fuse_readdir(
		          "/phdi1",
		          &directory,
		          &file_info );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			test_finished = 1;

			PHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			PHDI_TEST_ASSERT_NOT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
	PHDI_TEST_ASSERT_EQUAL_INT(
	 "test_finished",
	 test_finished,
	 1 );

	result = mount_fuse_releasedir(
	          "/phdi1",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* The function is repeated with a later memcpy failing until no memcpy fails
	 */
	test_finished = 0;

	for( test_number = 0;
	     ( test_finished == 0 ) && ( test_number < 64 );
	     test_number++ )
	{
		directory.number_of_entries           = 0;
		phdi_test_memcpy_attempts_before_fail = test_number;

		result = phdi_test_tools_mount_fuse_readdir(
		          "/",
		          &directory,
		          &file_info );

		if( phdi_test_memcpy_attempts_before_fail != -1 )
		{
			phdi_test_memcpy_attempts_before_fail = -1;

			test_finished = 1;

			PHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			PHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -EIO );
		}
	}
	PHDI_TEST_ASSERT_EQUAL_INT(
	 "test_finished",
	 test_finished,
	 1 );

#endif /* defined( HAVE_PHDI_TEST_MEMORY ) */

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	mount_fuse_destroy(
	 NULL );

	remove(
	 "phdi_test_mfuse_large.xml" );

	return( 1 );

on_error:
#if defined( HAVE_PHDI_TEST_MEMORY )
	phdi_test_malloc_attempts_before_fail = -1;
	phdi_test_memcpy_attempts_before_fail = -1;
#endif
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( ( memset_result != NULL )
	 && ( file_info.fh != 0 ) )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	if( phdimount_mount_handle != NULL )
	{
		mount_handle_free(
		 &phdimount_mount_handle,
		 NULL );
	}
	remove(
	 "phdi_test_mfuse_large.xml" );

	return( 0 );
}

#endif /* defined( PHDI_TEST_TOOLS_MOUNT_FUSE ) */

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

#if defined( PHDI_TEST_TOOLS_MOUNT_FUSE )

	if( phdi_test_tools_mount_fuse_create_fixture() != 1 )
	{
		goto on_error;
	}
	PHDI_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 phdi_test_tools_mount_fuse_set_stat_info );

	PHDI_TEST_RUN(
	 "mount_fuse operations",
	 phdi_test_tools_mount_fuse_operations );

	PHDI_TEST_RUN(
	 "mount_fuse limits",
	 phdi_test_tools_mount_fuse_limits );

	phdi_test_tools_mount_fuse_remove_fixture();

#endif /* defined( PHDI_TEST_TOOLS_MOUNT_FUSE ) */

	return( EXIT_SUCCESS );

#if defined( PHDI_TEST_TOOLS_MOUNT_FUSE )

on_error:
	phdi_test_tools_mount_fuse_remove_fixture();

	return( EXIT_FAILURE );

#endif /* defined( PHDI_TEST_TOOLS_MOUNT_FUSE ) */
}

