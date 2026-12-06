/*
 * Library data_stream type test program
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

#include "fsxfs_test_libcdata.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfdata.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_data_stream.h"
#include "../libfsxfs/libfsxfs_definitions.h"
#include "../libfsxfs/libfsxfs_extent.h"
#include "../libfsxfs/libfsxfs_inode.h"
#include "../libfsxfs/libfsxfs_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_data_stream_initialize_from_data function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_data_stream_initialize_from_data(
     void )
{
	uint8_t buffer[ 8 ];
	uint8_t inline_data[ 8 ] = { 'h', 'e', 'l', 'l', 'o', 'x', 'f', 's' };

	libcerror_error_t *error       = NULL;
	libfdata_stream_t *data_stream = NULL;
	ssize_t read_count             = 0;
	int result                     = 0;

	result = libfsxfs_data_stream_initialize_from_data(
	          &data_stream,
	          inline_data,
	          8,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "data_stream",
	 data_stream );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfdata_stream_read_buffer(
	              data_stream,
	              NULL,
	              buffer,
	              8,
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
	  inline_data,
	  8 ),
	 0 );

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Error cases
	 */
	result = libfsxfs_data_stream_initialize_from_data(
	          NULL,
	          inline_data,
	          8,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests libfsxfs_data_stream_initialize_from_extents and integer safety
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_data_stream_initialize_from_extents(
     void )
{
	libcerror_error_t *error        = NULL;
	libfdata_stream_t *data_stream  = NULL;
	libfsxfs_extent_t *extent       = NULL;
	libfsxfs_inode_t *inode         = NULL;
	libfsxfs_io_handle_t *io_handle = NULL;
	off64_t segment_offset          = 0;
	size64_t segment_size           = 0;
	uint32_t segment_flags          = 0;
	int entry_index                 = 0;
	int result                      = 0;
	int segment_file_index          = 0;

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size                           = 512;
	io_handle->allocation_group_size                = 4096;
	io_handle->number_of_relative_block_number_bits = 31;

	result = libfsxfs_inode_initialize(
	          &inode,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	inode->fork_type = LIBFSXFS_FORK_TYPE_EXTENTS;

	result = libcdata_array_initialize(
	          &( inode->data_extents_array ),
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_extent_initialize(
	          &extent,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent->logical_block_number  = 0;
	extent->physical_block_number = 5;
	extent->number_of_blocks      = 2;

	result = libcdata_array_append_entry(
	          inode->data_extents_array,
	          &entry_index,
	          (intptr_t *) extent,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Valid extent with number_of_relative_block_number_bits == 31
	 */
	result = libfsxfs_data_stream_initialize(
	          &data_stream,
	          io_handle,
	          inode,
	          1024,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "data_stream",
	 data_stream );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Large physical_block_number with bit 31 set after shift (would be negative if truncated to int)
	 */
	io_handle->number_of_relative_block_number_bits = 12;
	extent->physical_block_number                   = (uint64_t) 0x80000000ULL << 12;

	result = libfsxfs_data_stream_initialize_from_extents(
	          &data_stream,
	          io_handle,
	          inode,
	          1024,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "data_stream",
	 data_stream );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_get_segment_by_index(
	          data_stream,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "segment_offset",
	 segment_offset,
	 (off64_t) ( (uint64_t) 0x80000000ULL * 4096 * 512 ) );

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Physical block number whose computed byte offset overflows INT64_MAX
	 */
	io_handle->allocation_group_size                = 0x40000000UL;
	io_handle->number_of_relative_block_number_bits = 30;
	extent->physical_block_number                   = (uint64_t) 0x80000000ULL << 30;

	result = libfsxfs_data_stream_initialize_from_extents(
	          &data_stream,
	          io_handle,
	          inode,
	          1024,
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

	/* Overflowing number_of_blocks * block_size (> INT64_MAX)
	 */
	io_handle->allocation_group_size                = 4096;
	io_handle->number_of_relative_block_number_bits = 12;
	io_handle->block_size                           = 0x80000001UL;
	extent->physical_block_number                   = 0;
	extent->number_of_blocks                        = UINT32_MAX;

	result = libfsxfs_data_stream_initialize_from_extents(
	          &data_stream,
	          io_handle,
	          inode,
	          1024,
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

	io_handle->block_size = 512;

	/* Invalid number_of_relative_block_number_bits > 31
	 */
	extent->number_of_blocks                        = 1;
	io_handle->number_of_relative_block_number_bits = 32;

	result = libfsxfs_data_stream_initialize_from_extents(
	          &data_stream,
	          io_handle,
	          inode,
	          512,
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

	/* Error cases
	 */
	result = libfsxfs_data_stream_initialize_from_extents(
	          NULL,
	          io_handle,
	          inode,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_data_stream_initialize_from_extents(
	          &data_stream,
	          NULL,
	          inode,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_free(
	          &inode,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_io_handle_free(
	          &io_handle,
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
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	if( inode != NULL )
	{
		libfsxfs_inode_free(
		 &inode,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsxfs_io_handle_free(
		 &io_handle,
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
	 "libfsxfs_data_stream_initialize_from_data",
	 fsxfs_test_data_stream_initialize_from_data );

	FSXFS_TEST_RUN(
	 "libfsxfs_data_stream_initialize_from_extents",
	 fsxfs_test_data_stream_initialize_from_extents );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
