/*
 * Library block_tree_node type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "phdi_test_libcdata.h"
#include "phdi_test_libcerror.h"
#include "phdi_test_libphdi.h"
#include "phdi_test_macros.h"
#include "phdi_test_memory.h"
#include "phdi_test_unused.h"

#include "../libphdi/libphdi_block_descriptor.h"
#include "../libphdi/libphdi_block_tree_node.h"

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

/* Tests the libphdi_block_tree_node_initialize function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_block_tree_node_initialize(
     void )
{
	libcerror_error_t *error                   = NULL;
	libphdi_block_tree_node_t *block_tree_node = NULL;
	int result                                 = 0;

#if defined( HAVE_PHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 3;
	int number_of_memset_fail_tests            = 1;
	int test_number                            = 0;
#endif

	/* Test block_tree_node initialization (leaf node)
	 */
	result = libphdi_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
	          256,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "block_tree_node",
	 block_tree_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_block_tree_node_free(
	          &block_tree_node,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test block_tree_node initialization (branch node)
	 */
	result = libphdi_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024 * 1024,
	          512,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "block_tree_node",
	 block_tree_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_block_tree_node_free(
	          &block_tree_node,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libphdi_block_tree_node_initialize(
	          NULL,
	          0,
	          1024,
	          256,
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

	block_tree_node = (libphdi_block_tree_node_t *) 0x12345678UL;

	result = libphdi_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
	          256,
	          &error );

	block_tree_node = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libphdi_block_tree_node_initialize(
	          &block_tree_node,
	          -1,
	          1024,
	          256,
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

	result = libphdi_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          0,
	          256,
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

	result = libphdi_block_tree_node_initialize(
	          &block_tree_node,
	          1024,
	          (size64_t) INT64_MAX,
	          256,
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

	result = libphdi_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
	          0,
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
		/* Test libphdi_block_tree_node_initialize with malloc failing
		 */
		phdi_test_malloc_attempts_before_fail = test_number;

		result = libphdi_block_tree_node_initialize(
		          &block_tree_node,
		          0,
		          1024,
		          256,
		          &error );

		if( phdi_test_malloc_attempts_before_fail != -1 )
		{
			phdi_test_malloc_attempts_before_fail = -1;

			if( block_tree_node != NULL )
			{
				libphdi_block_tree_node_free(
				 &block_tree_node,
				 NULL,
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
			 "block_tree_node",
			 block_tree_node );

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
		/* Test libphdi_block_tree_node_initialize with memset failing
		 */
		phdi_test_memset_attempts_before_fail = test_number;

		result = libphdi_block_tree_node_initialize(
		          &block_tree_node,
		          0,
		          1024,
		          256,
		          &error );

		if( phdi_test_memset_attempts_before_fail != -1 )
		{
			phdi_test_memset_attempts_before_fail = -1;

			if( block_tree_node != NULL )
			{
				libphdi_block_tree_node_free(
				 &block_tree_node,
				 NULL,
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
			 "block_tree_node",
			 block_tree_node );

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
	if( block_tree_node != NULL )
	{
		libphdi_block_tree_node_free(
		 &block_tree_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_block_tree_node_free function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_block_tree_node_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libphdi_block_tree_node_free(
	          NULL,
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

/* Tests the libphdi_block_tree_node_get_sub_node_at_offset and
 * libphdi_block_tree_node_set_sub_node_at_offset functions
 * Returns 1 if successful or 0 if not
 */
int phdi_test_block_tree_node_sub_node_at_offset(
     void )
{
	libcerror_error_t *error                         = NULL;
	libphdi_block_tree_node_t *branch_node           = NULL;
	libphdi_block_tree_node_t *leaf_node             = NULL;
	libphdi_block_tree_node_t *retrieved_sub_node    = NULL;
	libphdi_block_tree_node_t *sub_node              = NULL;
	int result                                       = 0;

	/* Initialize test
	 */
	result = libphdi_block_tree_node_initialize(
	          &branch_node,
	          0,
	          1024 * 1024,
	          512,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "branch_node",
	 branch_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_block_tree_node_initialize(
	          &leaf_node,
	          0,
	          1024,
	          256,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "leaf_node",
	 leaf_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_block_tree_node_initialize(
	          &sub_node,
	          0,
	          branch_node->sub_node_size,
	          512,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "sub_node",
	 sub_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libphdi_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          0,
	          sub_node,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	sub_node = NULL;

	result = libphdi_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          0,
	          &retrieved_sub_node,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_sub_node",
	 retrieved_sub_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_sub_node_at_offset error cases
	 */
	result = libphdi_block_tree_node_get_sub_node_at_offset(
	          NULL,
	          0,
	          &retrieved_sub_node,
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

	result = libphdi_block_tree_node_get_sub_node_at_offset(
	          leaf_node,
	          0,
	          &retrieved_sub_node,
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

	result = libphdi_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          -1,
	          &retrieved_sub_node,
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

	result = libphdi_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          1024 * 1024,
	          &retrieved_sub_node,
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

	result = libphdi_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          0,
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

	/* Test set_sub_node_at_offset error cases
	 */
	result = libphdi_block_tree_node_set_sub_node_at_offset(
	          NULL,
	          0,
	          retrieved_sub_node,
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

	result = libphdi_block_tree_node_set_sub_node_at_offset(
	          leaf_node,
	          0,
	          retrieved_sub_node,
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

	result = libphdi_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          -1,
	          retrieved_sub_node,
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

	result = libphdi_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          1024 * 1024,
	          retrieved_sub_node,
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
	result = libphdi_block_tree_node_free(
	          &leaf_node,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "leaf_node",
	 leaf_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_block_tree_node_free(
	          &branch_node,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "branch_node",
	 branch_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( sub_node != NULL )
	{
		libphdi_block_tree_node_free(
		 &sub_node,
		 NULL,
		 NULL );
	}
	if( leaf_node != NULL )
	{
		libphdi_block_tree_node_free(
		 &leaf_node,
		 NULL,
		 NULL );
	}
	if( branch_node != NULL )
	{
		libphdi_block_tree_node_free(
		 &branch_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Tests the libphdi_block_tree_node_get_leaf_value_at_offset and
 * libphdi_block_tree_node_set_leaf_value_at_offset functions
 * Returns 1 if successful or 0 if not
 */
int phdi_test_block_tree_node_leaf_value_at_offset(
     void )
{
	libcerror_error_t *error                           = NULL;
	libphdi_block_descriptor_t *block_descriptor       = NULL;
	libphdi_block_descriptor_t *retrieved_descriptor   = NULL;
	libphdi_block_tree_node_t *branch_node             = NULL;
	libphdi_block_tree_node_t *leaf_node               = NULL;
	off64_t block_offset                               = 0;
	int result                                         = 0;

	/* Initialize test
	 */
	result = libphdi_block_tree_node_initialize(
	          &branch_node,
	          0,
	          1024 * 1024,
	          512,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "branch_node",
	 branch_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_block_tree_node_initialize(
	          &leaf_node,
	          0,
	          1024,
	          256,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "leaf_node",
	 leaf_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_block_descriptor_initialize(
	          &block_descriptor,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "block_descriptor",
	 block_descriptor );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libphdi_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          256,
	          block_descriptor,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	block_descriptor = NULL;

	result = libphdi_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          300,
	          &retrieved_descriptor,
	          &block_offset,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_descriptor",
	 retrieved_descriptor );

	PHDI_TEST_ASSERT_EQUAL_INT64(
	 "block_offset",
	 block_offset,
	 (int64_t) 44 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_leaf_value_at_offset error cases
	 */
	result = libphdi_block_tree_node_get_leaf_value_at_offset(
	          NULL,
	          300,
	          &retrieved_descriptor,
	          &block_offset,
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

	result = libphdi_block_tree_node_get_leaf_value_at_offset(
	          branch_node,
	          300,
	          &retrieved_descriptor,
	          &block_offset,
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

	result = libphdi_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          -1,
	          &retrieved_descriptor,
	          &block_offset,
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

	result = libphdi_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          1024,
	          &retrieved_descriptor,
	          &block_offset,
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

	result = libphdi_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          300,
	          &retrieved_descriptor,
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

	result = libphdi_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          300,
	          NULL,
	          &block_offset,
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

	/* Test set_leaf_value_at_offset error cases
	 */
	result = libphdi_block_tree_node_set_leaf_value_at_offset(
	          NULL,
	          256,
	          retrieved_descriptor,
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

	result = libphdi_block_tree_node_set_leaf_value_at_offset(
	          branch_node,
	          256,
	          retrieved_descriptor,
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

	result = libphdi_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          -1,
	          retrieved_descriptor,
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

	result = libphdi_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          1024,
	          retrieved_descriptor,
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
	result = libphdi_block_tree_node_free(
	          &leaf_node,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libphdi_block_descriptor_free,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "leaf_node",
	 leaf_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libphdi_block_tree_node_free(
	          &branch_node,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "branch_node",
	 branch_node );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( block_descriptor != NULL )
	{
		libphdi_block_descriptor_free(
		 &block_descriptor,
		 NULL );
	}
	if( leaf_node != NULL )
	{
		libphdi_block_tree_node_free(
		 &leaf_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libphdi_block_descriptor_free,
		 NULL );
	}
	if( branch_node != NULL )
	{
		libphdi_block_tree_node_free(
		 &branch_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* A value free function that fails
 * Returns -1 on error
 */
int phdi_test_block_tree_node_value_free_fail(
     intptr_t **value PHDI_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	PHDI_TEST_UNREFERENCED_PARAMETER( value )

	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_RUNTIME,
	 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
	 "unable to free value." );

	return( -1 );
}

/* Tests the block tree node functions with out of range indexes and failing values
 * Returns 1 if successful or 0 if not
 */
int phdi_test_block_tree_node_limits(
     void )
{
	libcdata_array_t *sub_nodes_array              = NULL;
	libcerror_error_t *error                       = NULL;
	libphdi_block_descriptor_t *block_descriptor   = NULL;
	libphdi_block_tree_node_t *block_tree_node     = NULL;
	libphdi_block_tree_node_t *sub_block_tree_node = NULL;
	off64_t block_offset                           = 0;
	int case_index                                 = 0;
	int result                                     = 0;

	/* A node that covers more entries than fit in an int
	 */
	result = libphdi_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          (size64_t) 1 << 48,
	          1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* case_index: 0 = get sub node, 1 = set sub node, 2 = get leaf value, 3 = set leaf value
	 */
	for( case_index = 0;
	     case_index < 4;
	     case_index++ )
	{
		block_tree_node->sub_node_size = 1;
		block_tree_node->is_leaf_node  = ( case_index < 2 ) ? 0 : 1;

		if( case_index == 0 )
		{
			result = libphdi_block_tree_node_get_sub_node_at_offset(
			          block_tree_node,
			          (off64_t) 1 << 40,
			          &sub_block_tree_node,
			          &error );
		}
		else if( case_index == 1 )
		{
			result = libphdi_block_tree_node_set_sub_node_at_offset(
			          block_tree_node,
			          (off64_t) 1 << 40,
			          block_tree_node,
			          &error );
		}
		else if( case_index == 2 )
		{
			result = libphdi_block_tree_node_get_leaf_value_at_offset(
			          block_tree_node,
			          (off64_t) 1 << 40,
			          &block_descriptor,
			          &block_offset,
			          &error );
		}
		else
		{
			result = libphdi_block_tree_node_set_leaf_value_at_offset(
			          block_tree_node,
			          (off64_t) 1 << 40,
			          block_descriptor,
			          &error );
		}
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
	/* Setting a value in a node without an array fails
	 */
	block_tree_node->sub_node_size = (size64_t) 1 << 40;
	block_tree_node->is_leaf_node  = 0;

	sub_nodes_array                  = block_tree_node->sub_nodes_array;
	block_tree_node->sub_nodes_array = NULL;

	result = libphdi_block_tree_node_set_sub_node_at_offset(
	          block_tree_node,
	          0,
	          block_tree_node,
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

	block_tree_node->is_leaf_node = 1;

	result = libphdi_block_tree_node_set_leaf_value_at_offset(
	          block_tree_node,
	          0,
	          block_descriptor,
	          &error );

	block_tree_node->sub_nodes_array = sub_nodes_array;
	sub_nodes_array                  = NULL;

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	block_tree_node->is_leaf_node = 0;

	result = libphdi_block_tree_node_free(
	          &block_tree_node,
	          NULL,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Freeing a leaf node with a value that cannot be freed fails
	 */
	result = libphdi_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          256,
	          1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_block_tree_node_set_leaf_value_at_offset(
	          block_tree_node,
	          0,
	          (libphdi_block_descriptor_t *) &block_offset,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_block_tree_node_free(
	          &block_tree_node,
	          &phdi_test_block_tree_node_value_free_fail,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

	libcerror_error_free(
	 &error );

	/* Freeing a node with a sub node that cannot be freed fails
	 */
	result = libphdi_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          256 * 256,
	          1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_block_tree_node_initialize(
	          &sub_block_tree_node,
	          0,
	          256,
	          1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_block_tree_node_set_leaf_value_at_offset(
	          sub_block_tree_node,
	          0,
	          (libphdi_block_descriptor_t *) &block_offset,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libphdi_block_tree_node_set_sub_node_at_offset(
	          block_tree_node,
	          0,
	          sub_block_tree_node,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	sub_block_tree_node = NULL;

	result = libphdi_block_tree_node_free(
	          &block_tree_node,
	          &phdi_test_block_tree_node_value_free_fail,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

	libcerror_error_free(
	 &error );

	/* Freeing a node without a sub nodes array fails
	 */
	result = libphdi_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          256 * 256,
	          1,
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	sub_nodes_array                  = block_tree_node->sub_nodes_array;
	block_tree_node->sub_nodes_array = NULL;

	result = libphdi_block_tree_node_free(
	          &block_tree_node,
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

	result = libcdata_array_free(
	          &sub_nodes_array,
	          NULL,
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
	if( sub_nodes_array != NULL )
	{
		libcdata_array_free(
		 &sub_nodes_array,
		 NULL,
		 NULL );
	}
	if( sub_block_tree_node != NULL )
	{
		libphdi_block_tree_node_free(
		 &sub_block_tree_node,
		 NULL,
		 NULL );
	}
	if( block_tree_node != NULL )
	{
		libphdi_block_tree_node_free(
		 &block_tree_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )

	PHDI_TEST_RUN(
	 "libphdi_block_tree_node_initialize",
	 phdi_test_block_tree_node_initialize );

	PHDI_TEST_RUN(
	 "libphdi_block_tree_node_free",
	 phdi_test_block_tree_node_free );

	PHDI_TEST_RUN(
	 "libphdi_block_tree_node_sub_node_at_offset",
	 phdi_test_block_tree_node_sub_node_at_offset );

	PHDI_TEST_RUN(
	 "libphdi_block_tree_node_leaf_value_at_offset",
	 phdi_test_block_tree_node_leaf_value_at_offset );

	PHDI_TEST_RUN(
	 "libphdi_block_tree_node limits",
	 phdi_test_block_tree_node_limits );

#endif /* defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPHDI_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}
