/*
 * Library buffer_data_handle type test program
 *
 * Copyright (C) 2020-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_buffer_data_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_buffer_data_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_buffer_data_handle_initialize(
     void )
{
	uint8_t data[ 16 ] = { 0 };

	libcerror_error_t *error                   = NULL;
	libfsxfs_buffer_data_handle_t *data_handle = NULL;
	int result                                 = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 1;
	int number_of_memset_fail_tests            = 1;
	int test_number                            = 0;
#endif

	result = libfsxfs_buffer_data_handle_initialize(
	          &data_handle,
	          data,
	          16,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_buffer_data_handle_free(
	          &data_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	/* Error cases
	 */
	result = libfsxfs_buffer_data_handle_initialize(
	          NULL,
	          data,
	          16,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	data_handle = (libfsxfs_buffer_data_handle_t *) 0x12345678UL;

	result = libfsxfs_buffer_data_handle_initialize(
	          &data_handle,
	          data,
	          16,
	          &error );

	data_handle = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_buffer_data_handle_initialize(
	          &data_handle,
	          data,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = libfsxfs_buffer_data_handle_initialize(
		          &data_handle,
		          data,
		          16,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( data_handle != NULL )
			{
				libfsxfs_buffer_data_handle_free(
				 &data_handle,
				 NULL );
			}
		}
		else
		{
			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		fsxfs_test_memset_attempts_before_fail = test_number;

		result = libfsxfs_buffer_data_handle_initialize(
		          &data_handle,
		          data,
		          16,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( data_handle != NULL )
			{
				libfsxfs_buffer_data_handle_free(
				 &data_handle,
				 NULL );
			}
		}
		else
		{
			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_handle != NULL )
	{
		libfsxfs_buffer_data_handle_free(
		 &data_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_buffer_data_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_buffer_data_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsxfs_buffer_data_handle_free(
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests libfsxfs_buffer_data_handle_read_segment_data and seek_segment_offset
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_buffer_data_handle_read_and_seek(
     void )
{
	uint8_t buffer[ 16 ];
	uint8_t source_data[ 16 ] = {
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
		0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f };

	libcerror_error_t *error                   = NULL;
	libfsxfs_buffer_data_handle_t *data_handle = NULL;
	off64_t offset                             = 0;
	ssize_t read_count                         = 0;
	int result                                 = 0;

	result = libfsxfs_buffer_data_handle_initialize(
	          &data_handle,
	          source_data,
	          16,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	offset = libfsxfs_buffer_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          4,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 4 );

	read_count = libfsxfs_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              8,
	              0,
	              0,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  buffer,
	  &( source_data[ 4 ] ),
	  8 ),
	 0 );

	/* Read past end returns remaining bytes (4)
	 */
	read_count = libfsxfs_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              8,
	              0,
	              0,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	/* Read at EOF returns 0
	 */
	read_count = libfsxfs_buffer_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              buffer,
	              8,
	              0,
	              0,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	/* Error cases
	 */
	offset = libfsxfs_buffer_data_handle_seek_segment_offset(
	          NULL,
	          NULL,
	          0,
	          0,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfsxfs_buffer_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          -1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsxfs_buffer_data_handle_read_segment_data(
	              NULL,
	              NULL,
	              0,
	              0,
	              buffer,
	              8,
	              0,
	              0,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_buffer_data_handle_free(
	          &data_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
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
	if( data_handle != NULL )
	{
		libfsxfs_buffer_data_handle_free(
		 &data_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FSXFS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSXFS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSXFS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSXFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FSXFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSXFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

	FSXFS_TEST_RUN(
	 "libfsxfs_buffer_data_handle_initialize",
	 fsxfs_test_buffer_data_handle_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_buffer_data_handle_free",
	 fsxfs_test_buffer_data_handle_free );

	FSXFS_TEST_RUN(
	 "libfsxfs_buffer_data_handle_read_and_seek",
	 fsxfs_test_buffer_data_handle_read_and_seek );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
