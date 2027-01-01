/*
 * Tools signal functions test program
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

#include "phdi_test_function_hooks.h"
#include "phdi_test_libcerror.h"
#include "phdi_test_macros.h"
#include "phdi_test_unused.h"

#include "../phditools/phditools_signal.h"

void phdi_test_tools_signal_handler_function(
      phditools_signal_t signal PHDI_TEST_ATTRIBUTE_UNUSED )
{
	PHDI_TEST_UNREFERENCED_PARAMETER( signal )
}

#if defined( WINAPI )

/* Tests the phditools_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_signal_handler(
     void )
{
	BOOL result = 0;

	/* Test regular cases
	 */
	result = phditools_signal_handler(
	          CTRL_C_EVENT );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) TRUE );

	result = phditools_signal_handler(
	          CTRL_LOGOFF_EVENT );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( WINAPI ) */

/* Tests the phditools_signal_attach function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_signal_attach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = phditools_signal_attach(
	          phdi_test_tools_signal_handler_function,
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
	result = phditools_signal_attach(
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

#if !defined( WINAPI ) && defined( PHDI_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	phdi_test_signal_attempts_before_fail = 0;

	result = phditools_signal_attach(
	          phdi_test_tools_signal_handler_function,
	          &error );

	if( phdi_test_signal_attempts_before_fail != -1 )
	{
		phdi_test_signal_attempts_before_fail = -1;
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
#endif /* !defined( WINAPI ) && defined( PHDI_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the phditools_signal_detach function
 * Returns 1 if successful or 0 if not
 */
int phdi_test_tools_signal_detach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = phditools_signal_detach(
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( WINAPI ) && defined( PHDI_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	phdi_test_signal_attempts_before_fail = 0;

	result = phditools_signal_detach(
	          &error );

	if( phdi_test_signal_attempts_before_fail != -1 )
	{
		phdi_test_signal_attempts_before_fail = -1;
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
	/* Restore the default signal handler
	 */
	result = phditools_signal_detach(
	          &error );

	PHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* !defined( WINAPI ) && defined( PHDI_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	PHDI_TEST_UNREFERENCED_PARAMETER( argc )
	PHDI_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( WINAPI )

	PHDI_TEST_RUN(
	 "phditools_signal_handler",
	 phdi_test_tools_signal_handler );

#endif /* defined( WINAPI ) */

	PHDI_TEST_RUN(
	 "phditools_signal_attach",
	 phdi_test_tools_signal_attach );

	PHDI_TEST_RUN(
	 "phditools_signal_detach",
	 phdi_test_tools_signal_detach );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
