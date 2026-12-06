/*
 * Library extent_btree type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsxfs_test_functions.h"
#include "fsxfs_test_libbfio.h"
#include "fsxfs_test_libcdata.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_definitions.h"
#include "../libfsxfs/libfsxfs_extent.h"
#include "../libfsxfs/libfsxfs_extent_btree.h"
#include "../libfsxfs/libfsxfs_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_extent_btree_initialize and free functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_extent_btree_initialize(
     void )
{
	libcerror_error_t *error              = NULL;
	libfsxfs_extent_btree_t *extent_btree = NULL;
	int result                            = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 1;
	int number_of_memset_fail_tests       = 1;
	int test_number                       = 0;
#endif

	result = libfsxfs_extent_btree_initialize(
	          &extent_btree,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "extent_btree",
	 extent_btree );

	result = libfsxfs_extent_btree_free(
	          &extent_btree,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "extent_btree",
	 extent_btree );

	/* Error cases
	 */
	result = libfsxfs_extent_btree_initialize(
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extent_btree_free(
	          NULL,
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

		result = libfsxfs_extent_btree_initialize(
		          &extent_btree,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( extent_btree != NULL )
			{
				libfsxfs_extent_btree_free(
				 &extent_btree,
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

		result = libfsxfs_extent_btree_initialize(
		          &extent_btree,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( extent_btree != NULL )
			{
				libfsxfs_extent_btree_free(
				 &extent_btree,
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
	if( extent_btree != NULL )
	{
		libfsxfs_extent_btree_free(
		 &extent_btree,
		 NULL );
	}
	return( 0 );
}

/* Tests extent B+ tree traversal and integer safety
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_extent_btree_get_extents_from_node(
     void )
{
	uint8_t block_data[ 512 ];
	uint8_t root_data[ 20 ];

	libbfio_handle_t *file_io_handle      = NULL;
	libcdata_array_t *extents_array       = NULL;
	libcerror_error_t *error              = NULL;
	libfsxfs_extent_btree_t *extent_btree = NULL;
	libfsxfs_io_handle_t *io_handle       = NULL;
	int number_of_extents                 = 0;
	int result                            = 0;

	/* Build a valid 512-byte BMAP leaf node at block 0:
	 * B+ tree header (24 bytes for v4 64-bit BMAP):
	 * signature = "BMAP", level = 0, number_of_records = 1,
	 * prev = -1, next = -1
	 * Followed by 16-byte extent record: logical=0, physical=2, blocks=3
	 */
	if( memory_set(
	     block_data,
	     0,
	     sizeof( block_data ) ) == NULL )
	{
		goto on_error;
	}

	block_data[ 0 ] = 'B';
	block_data[ 1 ] = 'M';
	block_data[ 2 ] = 'A';
	block_data[ 3 ] = 'P';
	/* level = 0, number_of_records = 1
	 */
	block_data[ 6 ] = 0x00;
	block_data[ 7 ] = 0x01;
	/* prev/next = 0xffffffffffffffff
	 */
	if( memory_set(
	     &( block_data[ 8 ] ),
	     0xff,
	     16 ) == NULL )
	{
		goto on_error;
	}
	/* Extent at offset 24: lower = (2 << 21) | 3 = 0x00400003
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( block_data[ 24 + 8 ] ),
	 (uint64_t) ( ( (uint64_t) 2 << 21 ) | 3 ) );

	/* Root node data: level = 1, number_of_records = 1, key = 0, sub_block_number = 0
	 */
	if( memory_set(
	     root_data,
	     0,
	     sizeof( root_data ) ) == NULL )
	{
		goto on_error;
	}

	root_data[ 1 ] = 0x01;
	root_data[ 3 ] = 0x01;

	result = libfsxfs_extent_btree_initialize(
	          &extent_btree,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent_btree->maximum_depth = 4;

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version                       = 4;
	io_handle->block_size                           = 512;
	io_handle->allocation_group_size                = 4096;
	io_handle->number_of_relative_block_number_bits = 31;

	result = libcdata_array_initialize(
	          &extents_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          block_data,
	          sizeof( block_data ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test root node -> leaf node with number_of_relative_block_number_bits == 31
	 * and trailing sparse extent addition (number_of_blocks = 5 > 3)
	 */
	result = libfsxfs_extent_btree_get_extents_from_root_node(
	          extent_btree,
	          io_handle,
	          file_io_handle,
	          5,
	          root_data,
	          sizeof( root_data ),
	          extents_array,
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extents_array,
	          &number_of_extents,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 2 );

	/* Test large block_number with bit 31 set after shift (negative if int)
	 */
	io_handle->number_of_relative_block_number_bits = 12;

	result = libfsxfs_extent_btree_get_extents_from_node(
	          extent_btree,
	          io_handle,
	          file_io_handle,
	          (uint64_t) 0x80000000ULL << 12,
	          extents_array,
	          0,
	          0,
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

	/* Test block_number exceeding UINT32_MAX after shift
	 */
	result = libfsxfs_extent_btree_get_extents_from_node(
	          extent_btree,
	          io_handle,
	          file_io_handle,
	          (uint64_t) 0x100000001ULL << 12,
	          extents_array,
	          0,
	          0,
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

	/* Test recursion depth out of bounds
	 */
	result = libfsxfs_extent_btree_get_extents_from_node(
	          extent_btree,
	          io_handle,
	          file_io_handle,
	          0,
	          extents_array,
	          0,
	          LIBFSXFS_MAXIMUM_RECURSION_DEPTH + 1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcdata_array_free(
	          &extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_extent_free,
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

	result = libfsxfs_extent_btree_free(
	          &extent_btree,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( extents_array != NULL )
	{
		libcdata_array_free(
		 &extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_extent_free,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsxfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( extent_btree != NULL )
	{
		libfsxfs_extent_btree_free(
		 &extent_btree,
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
	 "libfsxfs_extent_btree_initialize",
	 fsxfs_test_extent_btree_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_extent_btree_get_extents_from_node",
	 fsxfs_test_extent_btree_get_extents_from_node );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
