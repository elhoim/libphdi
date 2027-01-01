/*
 * Function hooks for testing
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
#include <types.h>

#if defined( HAVE_DIRENT_H )
#include <dirent.h>
#endif

#if defined( HAVE_LIBINTL_H ) || defined( ENABLE_NLS )
#include <libintl.h>
#endif

#if defined( HAVE_LOCALE_H )
#include <locale.h>
#endif

#include <time.h>

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define PHDI_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( PHDI_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef PHDI_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "phdi_test_function_hooks.h"

#if defined( PHDI_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*phdi_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int phdi_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( phdi_test_real_vfprintf == NULL )
	{
		phdi_test_real_vfprintf = dlsym(
		                           RTLD_NEXT,
		                           "vfprintf" );

		if( phdi_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( phdi_test_fprintf_attempts_before_fail == 0 )
	{
		phdi_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( phdi_test_fprintf_attempts_before_fail > 0 )
	{
		phdi_test_fprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = phdi_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

static int (*phdi_test_real_fclose)( FILE * ) = NULL;
int phdi_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( phdi_test_real_fclose == NULL )
	{
		phdi_test_real_fclose = dlsym(
		                         RTLD_NEXT,
		                         "fclose" );

		if( phdi_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( phdi_test_fclose_attempts_before_fail == 0 )
	{
		phdi_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( phdi_test_fclose_attempts_before_fail > 0 )
	{
		phdi_test_fclose_attempts_before_fail--;
	}
	return( phdi_test_real_fclose(
	         stream ) );
}

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*phdi_test_sighandler_t)( int );

static phdi_test_sighandler_t (*phdi_test_real_signal)( int, phdi_test_sighandler_t ) = NULL;
int phdi_test_signal_attempts_before_fail                                             = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
phdi_test_sighandler_t signal(
                        int signum,
                        phdi_test_sighandler_t handler )
{
	if( phdi_test_real_signal == NULL )
	{
		phdi_test_real_signal = dlsym(
		                         RTLD_NEXT,
		                         "signal" );

		if( phdi_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( phdi_test_signal_attempts_before_fail == 0 )
	{
		phdi_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( phdi_test_signal_attempts_before_fail > 0 )
	{
		phdi_test_signal_attempts_before_fail--;
	}
	return( phdi_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */

#if defined( HAVE_DIRENT_H )

static int (*phdi_test_real_closedir)( DIR * ) = NULL;
int phdi_test_closedir_attempts_before_fail = -1;

/* Custom closedir for testing function error cases
 * Closes the directory stream also when it returns -1 to indicate an error
 */
int closedir(
     DIR *directory_stream )
{
	if( phdi_test_real_closedir == NULL )
	{
		phdi_test_real_closedir = dlsym(
		                           RTLD_NEXT,
		                           "closedir" );

		if( phdi_test_real_closedir == NULL )
		{
			return( -1 );
		}
	}
	if( phdi_test_closedir_attempts_before_fail == 0 )
	{
		phdi_test_closedir_attempts_before_fail = -1;

		/* Close the directory stream so that no resources are leaked
		 */
		phdi_test_real_closedir(
		 directory_stream );

		return( -1 );
	}
	else if( phdi_test_closedir_attempts_before_fail > 0 )
	{
		phdi_test_closedir_attempts_before_fail--;
	}
	return( phdi_test_real_closedir(
	         directory_stream ) );
}

#endif /* defined( HAVE_DIRENT_H ) */

#if defined( ENABLE_NLS ) && defined( HAVE_BINDTEXTDOMAIN )

static char * (*phdi_test_real_bindtextdomain)( const char *, const char * ) = NULL;
int phdi_test_bindtextdomain_attempts_before_fail = -1;

/* Custom bindtextdomain for testing function error cases
 * Returns the directory name or NULL on error
 */
char * bindtextdomain(
     const char *domain_name,
     const char *directory_name )
{
	if( phdi_test_real_bindtextdomain == NULL )
	{
		phdi_test_real_bindtextdomain = dlsym(
		                                 RTLD_NEXT,
		                                 "bindtextdomain" );

		if( phdi_test_real_bindtextdomain == NULL )
		{
			return( NULL );
		}
	}
	if( phdi_test_bindtextdomain_attempts_before_fail == 0 )
	{
		phdi_test_bindtextdomain_attempts_before_fail = -1;

		return( NULL );
	}
	else if( phdi_test_bindtextdomain_attempts_before_fail > 0 )
	{
		phdi_test_bindtextdomain_attempts_before_fail--;
	}
	return( phdi_test_real_bindtextdomain(
	         domain_name,
	         directory_name ) );
}

#endif /* defined( ENABLE_NLS ) && defined( HAVE_BINDTEXTDOMAIN ) */

static int (*phdi_test_real_setvbuf)( FILE *, char *, int, size_t ) = NULL;
int phdi_test_setvbuf_attempts_before_fail = -1;

/* Custom setvbuf for testing function error cases
 * Returns 0 if successful or -1 on error
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	if( phdi_test_real_setvbuf == NULL )
	{
		phdi_test_real_setvbuf = dlsym(
		                          RTLD_NEXT,
		                          "setvbuf" );

		if( phdi_test_real_setvbuf == NULL )
		{
			return( -1 );
		}
	}
	if( phdi_test_setvbuf_attempts_before_fail == 0 )
	{
		phdi_test_setvbuf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( phdi_test_setvbuf_attempts_before_fail > 0 )
	{
		phdi_test_setvbuf_attempts_before_fail--;
	}
	return( phdi_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

#if defined( HAVE_LOCALECONV )

static struct lconv * (*phdi_test_real_localeconv)( void ) = NULL;
int phdi_test_localeconv_attempts_before_fail = -1;

/* Custom localeconv for testing function error cases
 * Returns the locale values or NULL on error
 */
struct lconv * localeconv(
     void )
{
	if( phdi_test_real_localeconv == NULL )
	{
		phdi_test_real_localeconv = dlsym(
		                             RTLD_NEXT,
		                             "localeconv" );

		if( phdi_test_real_localeconv == NULL )
		{
			return( NULL );
		}
	}
	if( phdi_test_localeconv_attempts_before_fail == 0 )
	{
		phdi_test_localeconv_attempts_before_fail = -1;

		return( NULL );
	}
	else if( phdi_test_localeconv_attempts_before_fail > 0 )
	{
		phdi_test_localeconv_attempts_before_fail--;
	}
	return( phdi_test_real_localeconv( ) );
}

#endif /* defined( HAVE_LOCALECONV ) */

#if defined( HAVE_CLOCK_GETTIME )

static int (*phdi_test_real_clock_gettime)( clockid_t, struct timespec * ) = NULL;
int phdi_test_clock_gettime_attempts_before_fail = -1;

/* Custom clock_gettime for testing function error cases
 * Returns 0 if successful or -1 on error
 */
int clock_gettime(
     clockid_t clock_identifier,
     struct timespec *time_structure )
{
	if( phdi_test_real_clock_gettime == NULL )
	{
		phdi_test_real_clock_gettime = dlsym(
		                                RTLD_NEXT,
		                                "clock_gettime" );

		if( phdi_test_real_clock_gettime == NULL )
		{
			return( -1 );
		}
	}
	if( phdi_test_clock_gettime_attempts_before_fail == 0 )
	{
		phdi_test_clock_gettime_attempts_before_fail = -1;

		return( -1 );
	}
	else if( phdi_test_clock_gettime_attempts_before_fail > 0 )
	{
		phdi_test_clock_gettime_attempts_before_fail--;
	}
	return( phdi_test_real_clock_gettime(
	         clock_identifier,
	         time_structure ) );
}

#endif /* defined( HAVE_CLOCK_GETTIME ) */

static int (*phdi_test_real_vsnprintf)( char *, size_t, const char *, va_list ) = NULL;
int phdi_test_snprintf_attempts_before_fail                                     = -1;

/* Custom snprintf for testing function error cases
 * Returns the number of characters of the formatted string or -1 on error
 */
int snprintf(
     char *string,
     size_t size,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( phdi_test_real_vsnprintf == NULL )
	{
		phdi_test_real_vsnprintf = dlsym(
		                            RTLD_NEXT,
		                            "vsnprintf" );

		if( phdi_test_real_vsnprintf == NULL )
		{
			return( -1 );
		}
	}
	if( phdi_test_snprintf_attempts_before_fail == 0 )
	{
		phdi_test_snprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( phdi_test_snprintf_attempts_before_fail > 0 )
	{
		phdi_test_snprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = phdi_test_real_vsnprintf(
	          string,
	          size,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( PHDI_TEST_FUNCTION_HOOKS ) */
