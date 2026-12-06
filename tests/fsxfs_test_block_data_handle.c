/*
 * Library block_data_handle type test program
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

#include "fsxfs_test_functions.h"
#include "fsxfs_test_libbfio.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfdata.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_block_data_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests libfsxfs_block_data_handle_read_segment_data and seek_segment_offset
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_block_data_handle_read_and_seek(
     void )
{
	uint8_t buffer[ 16 ];
	uint8_t source_data[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	off64_t offset                   = 0;
	ssize_t read_count               = 0;
	int result                       = 0;

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          source_data,
	          16,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Seek to offset 4 and read 8 bytes
	 */
	offset = libfsxfs_block_data_handle_seek_segment_offset(
	          NULL,
	          file_io_handle,
	          0,
	          0,
	          4,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 4 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfsxfs_block_data_handle_read_segment_data(
	              NULL,
	              file_io_handle,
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

	/* Sparse segment fills buffer with zeros
	 */
	if( memory_set(
	     buffer,
	     0xaa,
	     8 ) == NULL )
	{
		goto on_error;
	}

	read_count = libfsxfs_block_data_handle_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              buffer,
	              8,
	              LIBFDATA_RANGE_FLAG_IS_SPARSE,
	              0,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	FSXFS_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 (uint8_t) 0 );

	/* Test error cases
	 */
	read_count = libfsxfs_block_data_handle_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              NULL,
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

	offset = libfsxfs_block_data_handle_seek_segment_offset(
	          NULL,
	          file_io_handle,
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

	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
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
	 "libfsxfs_block_data_handle_read_and_seek",
	 fsxfs_test_block_data_handle_read_and_seek );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
