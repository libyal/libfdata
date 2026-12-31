/*
 * Library segments_array functions test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "fdata_test_libcdata.h"
#include "fdata_test_libcerror.h"
#include "fdata_test_libfdata.h"
#include "fdata_test_macros.h"
#include "fdata_test_memory.h"
#include "fdata_test_unused.h"

#include "../libfdata/libfdata_mapped_range.h"
#include "../libfdata/libfdata_range.h"
#include "../libfdata/libfdata_segments_array.h"

#if defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT )

/* Tests the libfdata_segments_array_get_segment_by_index function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_segments_array_get_segment_by_index(
     void )
{
	libcdata_array_t *mapped_ranges_array = NULL;
	libcdata_array_t *segments_array      = NULL;
	libcerror_error_t *error              = NULL;
	off64_t segment_offset                = 0;
	size64_t data_size                    = 0;
	size64_t segment_size                 = 0;
	uint32_t segment_flags                = 0;
	int result                            = 0;
	int segment_file_index                = 0;
	int segment_index                     = 0;

	/* Initialize test
	 */
	result = libcdata_array_initialize(
	          &segments_array,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "segments_array",
	 segments_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_initialize(
	          &mapped_ranges_array,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "mapped_ranges_array",
	 mapped_ranges_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_segments_array_append_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          &segment_index,
	          0,
	          1024,
	          512,
	          0x01,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_segments_array_get_segment_by_index(
	          segments_array,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "segment_file_index",
	 segment_file_index,
	 0 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_offset",
	 segment_offset,
	 (int64_t) 1024 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "segment_size",
	 segment_size,
	 (uint64_t) 512 );

	FDATA_TEST_ASSERT_EQUAL_UINT32(
	 "segment_flags",
	 segment_flags,
	 (uint32_t) 0x01 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_segments_array_get_segment_by_index(
	          NULL,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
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

	result = libfdata_segments_array_get_segment_by_index(
	          segments_array,
	          -1,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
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

	result = libfdata_segments_array_get_segment_by_index(
	          segments_array,
	          1,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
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

	result = libfdata_segments_array_get_segment_by_index(
	          segments_array,
	          0,
	          NULL,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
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

	result = libcdata_array_resize(
	          segments_array,
	          2,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_segments_array_get_segment_by_index(
	          segments_array,
	          1,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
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
	result = libcdata_array_free(
	          &mapped_ranges_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "mapped_ranges_array",
	 mapped_ranges_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_free(
	          &segments_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "segments_array",
	 segments_array );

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
	if( mapped_ranges_array != NULL )
	{
		libcdata_array_free(
		 &mapped_ranges_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
		 NULL );
	}
	if( segments_array != NULL )
	{
		libcdata_array_free(
		 &segments_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_segments_array_set_segment_by_index function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_segments_array_set_segment_by_index(
     void )
{
	libcdata_array_t *mapped_ranges_array = NULL;
	libcdata_array_t *segments_array      = NULL;
	libcerror_error_t *error              = NULL;
	size64_t data_size                    = 0;
	int result                            = 0;

#if defined( HAVE_FDATA_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 2;
	int test_number                       = 0;
#endif

	/* Initialize test
	 */
	result = libcdata_array_initialize(
	          &segments_array,
	          2,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "segments_array",
	 segments_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_initialize(
	          &mapped_ranges_array,
	          1,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "mapped_ranges_array",
	 mapped_ranges_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_segments_array_set_segment_by_index(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          0,
	          0,
	          1024,
	          512,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "data_size",
	 data_size,
	 (uint64_t) 512 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Overwrite existing segment
	 */
	result = libfdata_segments_array_set_segment_by_index(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          0,
	          1,
	          2048,
	          1024,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "data_size",
	 data_size,
	 (uint64_t) 1024 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_segments_array_set_segment_by_index(
	          segments_array,
	          mapped_ranges_array,
	          NULL,
	          0,
	          0,
	          1024,
	          512,
	          0,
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

	result = libfdata_segments_array_set_segment_by_index(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          0,
	          -1,
	          1024,
	          512,
	          0,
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

	result = libfdata_segments_array_set_segment_by_index(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          0,
	          0,
	          -1,
	          512,
	          0,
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

	result = libfdata_segments_array_set_segment_by_index(
	          NULL,
	          mapped_ranges_array,
	          &data_size,
	          0,
	          0,
	          1024,
	          512,
	          0,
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

	result = libfdata_segments_array_set_segment_by_index(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          -1,
	          0,
	          1024,
	          512,
	          0,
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

	/* Test with NULL mapped_ranges_array
	 */
	result = libfdata_segments_array_set_segment_by_index(
	          segments_array,
	          NULL,
	          &data_size,
	          0,
	          0,
	          1024,
	          512,
	          0,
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

	/* Test with index out of bounds in mapped_ranges_array
	 */
	result = libfdata_segments_array_set_segment_by_index(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          1,
	          0,
	          1024,
	          512,
	          0,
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

#if defined( HAVE_FDATA_TEST_MEMORY )

	result = libcdata_array_resize(
	          mapped_ranges_array,
	          2,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfdata_segments_array_set_segment_by_index with malloc failing
		 */
		fdata_test_malloc_attempts_before_fail = test_number;

		result = libfdata_segments_array_set_segment_by_index(
		          segments_array,
		          mapped_ranges_array,
		          &data_size,
		          1,
		          0,
		          1024,
		          512,
		          0,
		          &error );

		if( fdata_test_malloc_attempts_before_fail != -1 )
		{
			fdata_test_malloc_attempts_before_fail = -1;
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
	}
#endif /* defined( HAVE_FDATA_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libcdata_array_free(
	          &mapped_ranges_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "mapped_ranges_array",
	 mapped_ranges_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_free(
	          &segments_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "segments_array",
	 segments_array );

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
	if( mapped_ranges_array != NULL )
	{
		libcdata_array_free(
		 &mapped_ranges_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
		 NULL );
	}
	if( segments_array != NULL )
	{
		libcdata_array_free(
		 &segments_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_segments_array_prepend_segment function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_segments_array_prepend_segment(
     void )
{
	libcdata_array_t *mapped_ranges_array = NULL;
	libcdata_array_t *segments_array      = NULL;
	libcerror_error_t *error              = NULL;
	off64_t segment_offset                = 0;
	size64_t data_size                    = 0;
	size64_t invalid_data_size            = (size64_t) -1;
	size64_t segment_size                 = 0;
	uint32_t segment_flags                = 0;
	int result                            = 0;
	int segment_file_index                = 0;

#if defined( HAVE_FDATA_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 4;
	int test_number                       = 0;
#endif

	/* Initialize test
	 */
	result = libcdata_array_initialize(
	          &segments_array,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "segments_array",
	 segments_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_initialize(
	          &mapped_ranges_array,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "mapped_ranges_array",
	 mapped_ranges_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_segments_array_prepend_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          0,
	          2048,
	          1024,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "data_size",
	 data_size,
	 (uint64_t) 1024 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_segments_array_prepend_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          0,
	          1024,
	          512,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "data_size",
	 data_size,
	 (uint64_t) 1536 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_segments_array_get_segment_by_index(
	          segments_array,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_offset",
	 segment_offset,
	 (int64_t) 1024 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "segment_size",
	 segment_size,
	 (uint64_t) 512 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_segments_array_prepend_segment(
	          segments_array,
	          mapped_ranges_array,
	          NULL,
	          0,
	          1024,
	          512,
	          0,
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

	result = libfdata_segments_array_prepend_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          -1,
	          1024,
	          512,
	          0,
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

	result = libfdata_segments_array_prepend_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          0,
	          -1,
	          512,
	          0,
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

	result = libfdata_segments_array_prepend_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          0,
	          1024,
	          (size64_t) INT64_MAX + 1,
	          0,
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

	/* Test invalid data_size causing libfdata_mapped_range_set failure
	 */
	result = libfdata_segments_array_prepend_segment(
	          segments_array,
	          mapped_ranges_array,
	          &invalid_data_size,
	          0,
	          1024,
	          512,
	          0,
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

	/* Test NULL mapped_ranges_array
	 */
	result = libfdata_segments_array_prepend_segment(
	          segments_array,
	          NULL,
	          &data_size,
	          0,
	          1024,
	          512,
	          0,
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

	/* Test NULL segments_array (triggers on_error rollback)
	 */
	result = libfdata_segments_array_prepend_segment(
	          NULL,
	          mapped_ranges_array,
	          &data_size,
	          0,
	          1024,
	          512,
	          0,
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

#if defined( HAVE_FDATA_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfdata_segments_array_prepend_segment with malloc failing
		 */
		fdata_test_malloc_attempts_before_fail = test_number;

		result = libfdata_segments_array_prepend_segment(
		          segments_array,
		          mapped_ranges_array,
		          &data_size,
		          0,
		          1024,
		          512,
		          0,
		          &error );

		if( fdata_test_malloc_attempts_before_fail != -1 )
		{
			fdata_test_malloc_attempts_before_fail = -1;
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
	}
#endif /* defined( HAVE_FDATA_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libcdata_array_free(
	          &mapped_ranges_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "mapped_ranges_array",
	 mapped_ranges_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_free(
	          &segments_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "segments_array",
	 segments_array );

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
	if( mapped_ranges_array != NULL )
	{
		libcdata_array_free(
		 &mapped_ranges_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
		 NULL );
	}
	if( segments_array != NULL )
	{
		libcdata_array_free(
		 &segments_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_segments_array_append_segment function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_segments_array_append_segment(
     void )
{
	libcdata_array_t *mapped_ranges_array = NULL;
	libcdata_array_t *segments_array      = NULL;
	libcerror_error_t *error              = NULL;
	size64_t data_size                    = 0;
	int result                            = 0;
	int segment_index                     = 0;

#if defined( HAVE_FDATA_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 4;
	int test_number                       = 0;
#endif

	/* Initialize test
	 */
	result = libcdata_array_initialize(
	          &segments_array,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "segments_array",
	 segments_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_initialize(
	          &mapped_ranges_array,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "mapped_ranges_array",
	 mapped_ranges_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_segments_array_append_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          &segment_index,
	          0,
	          1024,
	          512,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "segment_index",
	 segment_index,
	 0 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "data_size",
	 data_size,
	 (uint64_t) 512 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_segments_array_append_segment(
	          segments_array,
	          mapped_ranges_array,
	          NULL,
	          &segment_index,
	          0,
	          1024,
	          512,
	          0,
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

	result = libfdata_segments_array_append_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          &segment_index,
	          -1,
	          1024,
	          512,
	          0,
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

	result = libfdata_segments_array_append_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          &segment_index,
	          0,
	          -1,
	          512,
	          0,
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

	result = libfdata_segments_array_append_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          &segment_index,
	          0,
	          1024,
	          (size64_t) INT64_MAX + 1,
	          0,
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

	result = libfdata_segments_array_append_segment(
	          segments_array,
	          NULL,
	          &data_size,
	          &segment_index,
	          0,
	          1024,
	          512,
	          0,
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

	result = libfdata_segments_array_append_segment(
	          NULL,
	          mapped_ranges_array,
	          &data_size,
	          &segment_index,
	          0,
	          1024,
	          512,
	          0,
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

	result = libfdata_segments_array_append_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          NULL,
	          0,
	          1024,
	          512,
	          0,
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

#if defined( HAVE_FDATA_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfdata_segments_array_append_segment with malloc failing
		 */
		fdata_test_malloc_attempts_before_fail = test_number;

		result = libfdata_segments_array_append_segment(
		          segments_array,
		          mapped_ranges_array,
		          &data_size,
		          &segment_index,
		          0,
		          1024,
		          512,
		          0,
		          &error );

		if( fdata_test_malloc_attempts_before_fail != -1 )
		{
			fdata_test_malloc_attempts_before_fail = -1;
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
	}
#endif /* defined( HAVE_FDATA_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libcdata_array_free(
	          &mapped_ranges_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "mapped_ranges_array",
	 mapped_ranges_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_free(
	          &segments_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "segments_array",
	 segments_array );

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
	if( mapped_ranges_array != NULL )
	{
		libcdata_array_free(
		 &mapped_ranges_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
		 NULL );
	}
	if( segments_array != NULL )
	{
		libcdata_array_free(
		 &segments_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_segments_array_calculate_mapped_ranges function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_segments_array_calculate_mapped_ranges(
     void )
{
	libcdata_array_t *mapped_ranges_array = NULL;
	libcdata_array_t *segments_array      = NULL;
	libcerror_error_t *error              = NULL;
	libfdata_mapped_range_t *mapped_range = NULL;
	off64_t mapped_range_offset           = 0;
	size64_t data_size                    = 0;
	size64_t mapped_range_size            = 0;
	int result                            = 0;
	int segment_index                     = 0;

	/* Initialize test
	 */
	result = libcdata_array_initialize(
	          &segments_array,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "segments_array",
	 segments_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_initialize(
	          &mapped_ranges_array,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "mapped_ranges_array",
	 mapped_ranges_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_segments_array_append_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          &segment_index,
	          0,
	          1024,
	          512,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_segments_array_append_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          &segment_index,
	          0,
	          2048,
	          1024,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_segments_array_calculate_mapped_ranges(
	          segments_array,
	          mapped_ranges_array,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_entry_by_index(
	          mapped_ranges_array,
	          1,
	          (intptr_t **) &mapped_range,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "mapped_range",
	 mapped_range );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_mapped_range_get(
	          mapped_range,
	          &mapped_range_offset,
	          &mapped_range_size,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "mapped_range_offset",
	 mapped_range_offset,
	 (int64_t) 512 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "mapped_range_size",
	 mapped_range_size,
	 (uint64_t) 1024 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_segments_array_calculate_mapped_ranges(
	          NULL,
	          mapped_ranges_array,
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

	result = libfdata_segments_array_calculate_mapped_ranges(
	          segments_array,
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

	/* Test with NULL mapped range entry
	 */
	result = libcdata_array_resize(
	          mapped_ranges_array,
	          3,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_set_entry_by_index(
	          mapped_ranges_array,
	          1,
	          NULL,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_mapped_range_free(
	          &mapped_range,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_segments_array_calculate_mapped_ranges(
	          segments_array,
	          mapped_ranges_array,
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

	/* Test with NULL segment entry
	 */
	result = libcdata_array_resize(
	          segments_array,
	          3,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_segments_array_calculate_mapped_ranges(
	          segments_array,
	          mapped_ranges_array,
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
	result = libcdata_array_free(
	          &mapped_ranges_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "mapped_ranges_array",
	 mapped_ranges_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_free(
	          &segments_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "segments_array",
	 segments_array );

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
	if( mapped_ranges_array != NULL )
	{
		libcdata_array_free(
		 &mapped_ranges_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
		 NULL );
	}
	if( segments_array != NULL )
	{
		libcdata_array_free(
		 &segments_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_segments_array_get_data_range_at_offset function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_segments_array_get_data_range_at_offset(
     void )
{
	libcdata_array_t *mapped_ranges_array = NULL;
	libcdata_array_t *segments_array      = NULL;
	libcerror_error_t *error              = NULL;
	libfdata_range_t *segment_data_range  = NULL;
	off64_t segment_data_offset           = 0;
	size64_t data_size                    = 0;
	int result                            = 0;
	int segment_index                     = 0;

	/* Initialize test
	 */
	result = libcdata_array_initialize(
	          &segments_array,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "segments_array",
	 segments_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_initialize(
	          &mapped_ranges_array,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "mapped_ranges_array",
	 mapped_ranges_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case with empty segments array
	 */
	result = libfdata_segments_array_get_data_range_at_offset(
	          segments_array,
	          0,
	          &segment_data_offset,
	          &segment_data_range,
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

	result = libfdata_segments_array_append_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          &segment_index,
	          0,
	          1024,
	          512,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_segments_array_append_segment(
	          segments_array,
	          mapped_ranges_array,
	          &data_size,
	          &segment_index,
	          0,
	          2048,
	          1024,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_segments_array_get_data_range_at_offset(
	          segments_array,
	          256,
	          &segment_data_offset,
	          &segment_data_range,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_data_offset",
	 segment_data_offset,
	 (int64_t) 256 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "segment_data_range",
	 segment_data_range );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_segments_array_get_data_range_at_offset(
	          segments_array,
	          768,
	          &segment_data_offset,
	          &segment_data_range,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_data_offset",
	 segment_data_offset,
	 (int64_t) 256 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "segment_data_range",
	 segment_data_range );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_segments_array_get_data_range_at_offset(
	          NULL,
	          0,
	          &segment_data_offset,
	          &segment_data_range,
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

	result = libfdata_segments_array_get_data_range_at_offset(
	          segments_array,
	          0,
	          NULL,
	          &segment_data_range,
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

	result = libfdata_segments_array_get_data_range_at_offset(
	          segments_array,
	          0,
	          &segment_data_offset,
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

	result = libfdata_segments_array_get_data_range_at_offset(
	          segments_array,
	          -1,
	          &segment_data_offset,
	          &segment_data_range,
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

	result = libfdata_segments_array_get_data_range_at_offset(
	          segments_array,
	          1536,
	          &segment_data_offset,
	          &segment_data_range,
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

	/* Test with NULL segment entry
	 */
	result = libcdata_array_resize(
	          segments_array,
	          3,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_segments_array_get_data_range_at_offset(
	          segments_array,
	          1536,
	          &segment_data_offset,
	          &segment_data_range,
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
	result = libcdata_array_free(
	          &mapped_ranges_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "mapped_ranges_array",
	 mapped_ranges_array );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_free(
	          &segments_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "segments_array",
	 segments_array );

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
	if( mapped_ranges_array != NULL )
	{
		libcdata_array_free(
		 &mapped_ranges_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_mapped_range_free,
		 NULL );
	}
	if( segments_array != NULL )
	{
		libcdata_array_free(
		 &segments_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfdata_range_free,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT )

	FDATA_TEST_RUN(
	 "libfdata_segments_array_get_segment_by_index",
	 fdata_test_segments_array_get_segment_by_index );

	FDATA_TEST_RUN(
	 "libfdata_segments_array_set_segment_by_index",
	 fdata_test_segments_array_set_segment_by_index );

	FDATA_TEST_RUN(
	 "libfdata_segments_array_prepend_segment",
	 fdata_test_segments_array_prepend_segment );

	FDATA_TEST_RUN(
	 "libfdata_segments_array_append_segment",
	 fdata_test_segments_array_append_segment );

	FDATA_TEST_RUN(
	 "libfdata_segments_array_calculate_mapped_ranges",
	 fdata_test_segments_array_calculate_mapped_ranges );

	FDATA_TEST_RUN(
	 "libfdata_segments_array_get_data_range_at_offset",
	 fdata_test_segments_array_get_data_range_at_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT ) */
}
