/*
 * Library notification functions test program
 *
 * Copyright (C) 2010-2027, Joachim Metz <joachim.metz@gmail.com>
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

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define FDATA_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( FDATA_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef FDATA_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fdata_test_libcerror.h"
#include "fdata_test_libfdata.h"
#include "fdata_test_macros.h"
#include "fdata_test_unused.h"

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ ) && !defined( __CYGWIN__ ) && !defined( LIBFDATA_DLL_IMPORT )
#define HAVE_FDATA_TEST_FUNCTION_HOOK	1
#endif

#if defined( HAVE_FDATA_TEST_FUNCTION_HOOK )

static int (*fdata_test_real_fclose)( FILE * ) = NULL;
int fdata_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing error cases
 * Returns 0 if successful or EOF on error
 */
int fclose(
     FILE *stream )
{
	int result = 0;

	if( fdata_test_real_fclose == NULL )
	{
		fdata_test_real_fclose = dlsym(
		                          RTLD_NEXT,
		                          "fclose" );

		if( fdata_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( fdata_test_fclose_attempts_before_fail == 0 )
	{
		fdata_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( fdata_test_fclose_attempts_before_fail > 0 )
	{
		fdata_test_fclose_attempts_before_fail--;
	}
	result = fdata_test_real_fclose(
	          stream );

	return( result );
}

#endif /* defined( HAVE_FDATA_TEST_FUNCTION_HOOK ) */

/* Tests the libfdata_notify_set_verbose function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_notify_set_verbose(
     void )
{
	/* Test invocation of function only
	 */
	libfdata_notify_set_verbose(
	 0 );

	return( 1 );
}

/* Tests the libfdata_notify_set_stream function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_notify_set_stream(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfdata_notify_set_stream(
	          NULL,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FDATA_TEST_FUNCTION_HOOK )

	/* Test error cases
	 */
	result = libfdata_notify_stream_open(
	          "notify_stream.log",
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fdata_test_fclose_attempts_before_fail = 0;

	result = libfdata_notify_set_stream(
	          NULL,
	          &error );

	if( fdata_test_fclose_attempts_before_fail != -1 )
	{
		fdata_test_fclose_attempts_before_fail = -1;
	}
	else
	{
		FDATA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FDATA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Close the stream left open by the failed close attempt
	 */
	result = libfdata_notify_stream_close(
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_FDATA_TEST_FUNCTION_HOOK ) */

	return( 1 );

on_error:
#if defined( HAVE_FDATA_TEST_FUNCTION_HOOK )
	fdata_test_fclose_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfdata_notify_stream_open function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_notify_stream_open(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfdata_notify_stream_open(
	          "notify_stream.log",
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_notify_stream_open(
	          NULL,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_notify_stream_close(
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfdata_notify_stream_close function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_notify_stream_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfdata_notify_stream_close(
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FDATA_TEST_FUNCTION_HOOK )

	/* Test error cases
	 */
	result = libfdata_notify_stream_open(
	          "notify_stream.log",
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fdata_test_fclose_attempts_before_fail = 0;

	result = libfdata_notify_stream_close(
	          &error );

	if( fdata_test_fclose_attempts_before_fail != -1 )
	{
		fdata_test_fclose_attempts_before_fail = -1;
	}
	else
	{
		FDATA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FDATA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Close the stream left open by the failed close attempt
	 */
	result = libfdata_notify_stream_close(
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_FDATA_TEST_FUNCTION_HOOK ) */

	return( 1 );

on_error:
#if defined( HAVE_FDATA_TEST_FUNCTION_HOOK )
	fdata_test_fclose_attempts_before_fail = -1;
#endif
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
     int argc FDATA_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FDATA_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FDATA_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FDATA_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FDATA_TEST_UNREFERENCED_PARAMETER( argc )
	FDATA_TEST_UNREFERENCED_PARAMETER( argv )

	FDATA_TEST_RUN(
	 "libfdata_notify_set_verbose",
	 fdata_test_notify_set_verbose );

	FDATA_TEST_RUN(
	 "libfdata_notify_set_stream",
	 fdata_test_notify_set_stream );

	FDATA_TEST_RUN(
	 "libfdata_notify_stream_open",
	 fdata_test_notify_stream_open );

	FDATA_TEST_RUN(
	 "libfdata_notify_stream_close",
	 fdata_test_notify_stream_close );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
