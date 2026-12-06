/*
 * Library attributes type test program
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
#include "fsxfs_test_libfdata.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_attribute_values.h"
#include "../libfsxfs/libfsxfs_attributes.h"
#include "../libfsxfs/libfsxfs_block_descriptor.h"
#include "../libfsxfs/libfsxfs_block_tree.h"
#include "../libfsxfs/libfsxfs_definitions.h"
#include "../libfsxfs/libfsxfs_extent.h"
#include "../libfsxfs/libfsxfs_inode.h"
#include "../libfsxfs/libfsxfs_io_handle.h"

/* Branch attributes block
 */
uint8_t fsxfs_test_attributes_block_data1[ 512 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0xbe, 0x00, 0x00, 0x00, 0x10, 0x00, 0x01,
	0x1e, 0x46, 0xde, 0xf5, 0x00, 0x00, 0x00, 0x01, 0x23, 0x6f, 0x78, 0x3b, 0x00, 0x00, 0x00, 0x02,
	0x23, 0x6f, 0x78, 0xb7, 0x00, 0x00, 0x00, 0x0c, 0x23, 0x6f, 0x78, 0xbc, 0x00, 0x00, 0x00, 0x0e,
	0x23, 0x6f, 0x79, 0x37, 0x00, 0x00, 0x00, 0x0d, 0x23, 0x6f, 0x79, 0x3d, 0x00, 0x00, 0x00, 0x0b,
	0x23, 0x6f, 0x79, 0xb9, 0x00, 0x00, 0x00, 0x08, 0x23, 0x6f, 0x79, 0xbe, 0x00, 0x00, 0x00, 0x0a,
	0x23, 0x6f, 0x7a, 0x39, 0x00, 0x00, 0x00, 0x09, 0x23, 0x6f, 0x7a, 0x3f, 0x00, 0x00, 0x00, 0x05,
	0x23, 0x6f, 0x7a, 0xbb, 0x00, 0x00, 0x00, 0x04, 0x23, 0x6f, 0x7b, 0xb6, 0x00, 0x00, 0x00, 0x07,
	0x23, 0x6f, 0x7b, 0xbb, 0x00, 0x00, 0x00, 0x06, 0x23, 0x6f, 0x7f, 0x3b, 0x00, 0x00, 0x00, 0x03,
	0x23, 0x6f, 0x7f, 0xbb, 0x00, 0x00, 0x00, 0x0f, 0xcd, 0x3a, 0x75, 0xd6, 0x00, 0x00, 0x00, 0x10,
	0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x31, 0x30, 0x45, 0x78, 0x74, 0x65, 0x6e, 0x64, 0x65, 0x64,
	0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x31, 0x30, 0x00, 0x00,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x39, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x39,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x38, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x38,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x37, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x37,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x36, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x36,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x35, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x35,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x34, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x34,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x33, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x33,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x32, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x32,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x31, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x31,
	0x00, 0x25, 0x07, 0x73, 0x65, 0x6c, 0x69, 0x6e, 0x75, 0x78, 0x75, 0x6e, 0x63, 0x6f, 0x6e, 0x66,
	0x69, 0x6e, 0x65, 0x64, 0x5f, 0x75, 0x3a, 0x6f, 0x62, 0x6a, 0x65, 0x63, 0x74, 0x5f, 0x72, 0x3a,
	0x75, 0x6e, 0x6c, 0x61, 0x62, 0x65, 0x6c, 0x65, 0x64, 0x5f, 0x74, 0x3a, 0x73, 0x30, 0x00, 0x00 };

/* Leaf attributes block
 */
uint8_t fsxfs_test_attributes_block_data2[ 512 ] = {
	0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0xfb, 0xee, 0x00, 0x00, 0x00, 0x06, 0x00, 0xc0,
	0x00, 0x8c, 0x01, 0x00, 0x00, 0x78, 0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x1e, 0x46, 0xde, 0xf0, 0x01, 0x10, 0x01, 0x00, 0x1e, 0x46, 0xde, 0xf1, 0x00, 0xf0, 0x01, 0x00,
	0x1e, 0x46, 0xde, 0xf2, 0x01, 0x50, 0x01, 0x00, 0x1e, 0x46, 0xde, 0xf3, 0x01, 0x30, 0x01, 0x00,
	0x1e, 0x46, 0xde, 0xf4, 0x01, 0x90, 0x01, 0x00, 0x1e, 0x46, 0xde, 0xf5, 0x01, 0x70, 0x01, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x37, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x37,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x36, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x36,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x35, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x35,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x34, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x34,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x33, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x33,
	0x00, 0x15, 0x08, 0x6d, 0x79, 0x78, 0x61, 0x74, 0x74, 0x72, 0x32, 0x45, 0x78, 0x74, 0x65, 0x6e,
	0x64, 0x65, 0x64, 0x20, 0x61, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0x3a, 0x20, 0x32,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Helper to append an attributes extent to an inode
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_attributes_append_extent(
     libfsxfs_inode_t *inode,
     uint64_t logical_block_number,
     uint64_t physical_block_number,
     uint64_t number_of_blocks,
     libcerror_error_t **error )
{
	libfsxfs_extent_t *extent = NULL;
	int entry_index           = 0;

	if( inode->attributes_extents_array == NULL )
	{
		if( libcdata_array_initialize(
		     &( inode->attributes_extents_array ),
		     0,
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	if( libfsxfs_extent_initialize(
	     &extent,
	     error ) != 1 )
	{
		return( -1 );
	}
	extent->logical_block_number  = logical_block_number;
	extent->physical_block_number = physical_block_number;
	extent->number_of_blocks      = number_of_blocks;

	if( libcdata_array_append_entry(
	     inode->attributes_extents_array,
	     &entry_index,
	     (intptr_t *) extent,
	     error ) != 1 )
	{
		libfsxfs_extent_free(
		 &extent,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

/* Tests the libfsxfs_attributes_read_branch_values function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_attributes_read_branch_values(
     void )
{
	libbfio_handle_t *file_io_handle            = NULL;
	libcdata_array_t *extended_attributes_array = NULL;
	libcerror_error_t *error                    = NULL;
	libfsxfs_block_tree_t *node_block_tree      = NULL;
	libfsxfs_inode_t *inode                     = NULL;
	libfsxfs_io_handle_t *io_handle             = NULL;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->volume_size                          = 4096;
	io_handle->format_version                       = 4;
	io_handle->block_size                           = 512;
	io_handle->allocation_group_size                = 16;
	io_handle->inode_size                           = 256;
	io_handle->number_of_relative_block_number_bits = 4;

	result = libfsxfs_inode_initialize(
	          &inode,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "inode",
	 inode );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_block_tree_initialize(
	          &node_block_tree,
	          io_handle->volume_size,
	          io_handle->block_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_block_tree",
	 node_block_tree );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_initialize(
	          &extended_attributes_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "extended_attributes_array",
	 extended_attributes_array );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize file IO handle
	 */
	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          fsxfs_test_attributes_block_data2,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_attributes_read_branch_values(
	          NULL,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          fsxfs_test_attributes_block_data1,
	          512,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_read_branch_values(
	          io_handle,
	          NULL,
	          inode,
	          node_block_tree,
	          fsxfs_test_attributes_block_data1,
	          512,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_read_branch_values(
	          io_handle,
	          file_io_handle,
	          NULL,
	          node_block_tree,
	          fsxfs_test_attributes_block_data1,
	          512,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_read_branch_values(
	          io_handle,
	          file_io_handle,
	          inode,
	          NULL,
	          fsxfs_test_attributes_block_data1,
	          512,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_read_branch_values(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          NULL,
	          512,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_read_branch_values(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          fsxfs_test_attributes_block_data1,
	          (size_t) SSIZE_MAX + 1,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_read_branch_values(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          fsxfs_test_attributes_block_data1,
	          512,
	          NULL,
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

	result = libfsxfs_attributes_read_branch_values(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          fsxfs_test_attributes_block_data1,
	          512,
	          extended_attributes_array,
	          -1,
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

	result = libfsxfs_attributes_read_branch_values(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          fsxfs_test_attributes_block_data1,
	          512,
	          extended_attributes_array,
	          LIBFSXFS_MAXIMUM_RECURSION_DEPTH + 1,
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

	/* Clean up file IO handle
	 */
	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libcdata_array_free(
	          &extended_attributes_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "extended_attributes_array",
	 extended_attributes_array );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_block_tree_free(
	          &node_block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "node_block_tree",
	 node_block_tree );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_inode_free(
	          &inode,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "inode",
	 inode );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_io_handle_free(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	if( extended_attributes_array != NULL )
	{
		libcdata_array_free(
		 &extended_attributes_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
		 NULL );
	}
	if( node_block_tree != NULL )
	{
		libfsxfs_block_tree_free(
		 &node_block_tree,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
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

/* Tests the libfsxfs_attributes_read_leaf_values function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_attributes_read_leaf_values(
     void )
{
	libcdata_array_t *extended_attributes_array = NULL;
	libcerror_error_t *error                    = NULL;
	libfsxfs_io_handle_t *io_handle             = NULL;
	int number_of_entries                       = 0;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->format_version = 4;
	io_handle->block_size     = 512;
	io_handle->inode_size     = 256;

	result = libcdata_array_initialize(
	          &extended_attributes_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "extended_attributes_array",
	 extended_attributes_array );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsxfs_attributes_read_leaf_values(
	          io_handle,
	          fsxfs_test_attributes_block_data2,
	          512,
	          extended_attributes_array,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extended_attributes_array,
	          &number_of_entries,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 6 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_attributes_read_leaf_values(
	          NULL,
	          fsxfs_test_attributes_block_data2,
	          512,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_read_leaf_values(
	          io_handle,
	          NULL,
	          512,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_read_leaf_values(
	          io_handle,
	          fsxfs_test_attributes_block_data2,
	          (size_t) SSIZE_MAX + 1,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_read_leaf_values(
	          io_handle,
	          fsxfs_test_attributes_block_data2,
	          512,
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

	/* Clean up
	 */
	result = libcdata_array_free(
	          &extended_attributes_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "extended_attributes_array",
	 extended_attributes_array );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_io_handle_free(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extended_attributes_array != NULL )
	{
		libcdata_array_free(
		 &extended_attributes_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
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

/* Tests the libfsxfs_attributes_read_from_block function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_attributes_read_from_block(
     void )
{
	uint8_t image_data[ 1536 ];

	libbfio_handle_t *file_io_handle            = NULL;
	libcdata_array_t *extended_attributes_array = NULL;
	libcerror_error_t *error                    = NULL;
	libfsxfs_block_tree_t *node_block_tree      = NULL;
	libfsxfs_extent_t *extent                   = NULL;
	libfsxfs_inode_t *inode                     = NULL;
	libfsxfs_io_handle_t *io_handle             = NULL;
	int number_of_entries                       = 0;
	int result                                  = 0;

	/* Build a 3-block (1536-byte) image:
	 * Block 0: DA-node branch (0xfebe) with 2 entries pointing to blocks 1 and 2
	 * Block 1: valid leaf block (0xfbee) with 6 attributes
	 * Block 2: valid leaf block (0xfbee) with 6 attributes
	 */
	if( memory_set(
	     image_data,
	     0,
	     sizeof( image_data ) ) == NULL )
	{
		goto on_error;
	}

	/* Block 0: branch header (v1 block header + v2 branch header + 2 entries)
	 */
	image_data[ 8 ]  = 0xfe;
	image_data[ 9 ]  = 0xbe;
	image_data[ 12 ] = 0x00;
	image_data[ 13 ] = 0x02;
	image_data[ 14 ] = 0x00;
	image_data[ 15 ] = 0x01;
	/* Entry 0 -> sub_block_number = 1
	 */
	image_data[ 20 ] = 0x00;
	image_data[ 21 ] = 0x00;
	image_data[ 22 ] = 0x00;
	image_data[ 23 ] = 0x01;
	/* Entry 1 -> sub_block_number = 2
	 */
	image_data[ 28 ] = 0x00;
	image_data[ 29 ] = 0x00;
	image_data[ 30 ] = 0x00;
	image_data[ 31 ] = 0x02;

	/* Blocks 1 and 2: valid leaf blocks
	 */
	if( memory_copy(
	     &( image_data[ 512 ] ),
	     fsxfs_test_attributes_block_data2,
	     512 ) == NULL )
	{
		goto on_error;
	}

	if( memory_copy(
	     &( image_data[ 1024 ] ),
	     fsxfs_test_attributes_block_data2,
	     512 ) == NULL )
	{
		goto on_error;
	}

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->volume_size                          = sizeof( image_data );
	io_handle->format_version                       = 4;
	io_handle->block_size                           = 512;
	io_handle->allocation_group_size                = 16;
	io_handle->inode_size                           = 256;
	io_handle->number_of_relative_block_number_bits = 4;

	result = libfsxfs_inode_initialize(
	          &inode,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "inode",
	 inode );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsxfs_test_attributes_append_extent(
	          inode,
	          0,
	          0,
	          3,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          sizeof( image_data ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test valid non-overlapping attribute B-tree
	 */
	result = libfsxfs_block_tree_initialize(
	          &node_block_tree,
	          io_handle->volume_size,
	          io_handle->block_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &extended_attributes_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          0,
	          extended_attributes_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extended_attributes_array,
	          &number_of_entries,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 12 );

	result = libcdata_array_free(
	          &extended_attributes_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_block_tree_free(
	          &node_block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test DAG / duplicate shared leaf block (0xfebe with both entries -> block 1)
	 */
	image_data[ 31 ] = 0x01;

	result = libfsxfs_block_tree_initialize(
	          &node_block_tree,
	          io_handle->volume_size,
	          io_handle->block_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &extended_attributes_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          0,
	          extended_attributes_array,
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

	result = libfsxfs_block_tree_free(
	          &node_block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test number_of_relative_block_number_bits == 31 (no signed shift UB)
	 */
	image_data[ 31 ] = 0x02;

	io_handle->number_of_relative_block_number_bits = 31;

	result = libfsxfs_block_tree_initialize(
	          &node_block_tree,
	          io_handle->volume_size,
	          io_handle->block_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          1,
	          extended_attributes_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_block_tree_free(
	          &node_block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test large physical_block_number with bit 31 set after shift (negative if int)
	 */
	result = libfsxfs_inode_get_attributes_extent_by_index(
	          inode,
	          0,
	          &extent,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->number_of_relative_block_number_bits = 12;
	io_handle->allocation_group_size                = 4096;
	extent->physical_block_number                   = (uint64_t) 0x80000000ULL << 12;

	result = libfsxfs_block_tree_initialize(
	          &node_block_tree,
	          io_handle->volume_size,
	          io_handle->block_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          0,
	          extended_attributes_array,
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

	/* Test physical_block_number exceeding UINT32_MAX after shift (truncates if int)
	 */
	extent->physical_block_number = (uint64_t) 0x100000001ULL << 12;

	result = libfsxfs_attributes_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          0,
	          extended_attributes_array,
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

	/* Test invalid number_of_relative_block_number_bits > 31
	 */
	io_handle->number_of_relative_block_number_bits = 32;
	extent->physical_block_number                   = 0;

	result = libfsxfs_attributes_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          0,
	          extended_attributes_array,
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
	io_handle->number_of_relative_block_number_bits = 4;

	result = libfsxfs_attributes_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          0,
	          extended_attributes_array,
	          LIBFSXFS_MAXIMUM_RECURSION_DEPTH + 1,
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
	          &extended_attributes_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_block_tree_free(
	          &node_block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( extended_attributes_array != NULL )
	{
		libcdata_array_free(
		 &extended_attributes_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
		 NULL );
	}
	if( node_block_tree != NULL )
	{
		libfsxfs_block_tree_free(
		 &node_block_tree,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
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

/* Tests the libfsxfs_attributes_read_from_inode function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_attributes_read_from_inode(
     void )
{
	uint8_t image_data[ 1536 ];

	libbfio_handle_t *file_io_handle            = NULL;
	libcdata_array_t *extended_attributes_array = NULL;
	libcerror_error_t *error                    = NULL;
	libfsxfs_inode_t *inode                     = NULL;
	libfsxfs_io_handle_t *io_handle             = NULL;
	int number_of_entries                       = 0;
	int result                                  = 0;

	/* Build valid v4 attribute B-tree: block 0 (0xfebe) -> blocks 1 and 2 (0xfbee)
	 */
	if( memory_set(
	     image_data,
	     0,
	     sizeof( image_data ) ) == NULL )
	{
		goto on_error;
	}

	image_data[ 8 ]  = 0xfe;
	image_data[ 9 ]  = 0xbe;
	image_data[ 12 ] = 0x00;
	image_data[ 13 ] = 0x02;
	image_data[ 14 ] = 0x00;
	image_data[ 15 ] = 0x01;
	image_data[ 23 ] = 0x01;
	image_data[ 31 ] = 0x02;

	if( memory_copy(
	     &( image_data[ 512 ] ),
	     fsxfs_test_attributes_block_data2,
	     512 ) == NULL )
	{
		goto on_error;
	}

	if( memory_copy(
	     &( image_data[ 1024 ] ),
	     fsxfs_test_attributes_block_data2,
	     512 ) == NULL )
	{
		goto on_error;
	}

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->volume_size                          = sizeof( image_data );
	io_handle->format_version                       = 4;
	io_handle->block_size                           = 512;
	io_handle->allocation_group_size                = 16;
	io_handle->inode_size                           = 256;
	io_handle->number_of_relative_block_number_bits = 4;

	result = libfsxfs_inode_initialize(
	          &inode,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	inode->attributes_fork_offset = 128;
	inode->attributes_fork_type   = LIBFSXFS_FORK_TYPE_EXTENTS;

	result = fsxfs_test_attributes_append_extent(
	          inode,
	          0,
	          0,
	          3,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &extended_attributes_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          sizeof( image_data ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test valid B-tree parsing via libfsxfs_attributes_read_from_inode
	 */
	result = libfsxfs_attributes_read_from_inode(
	          io_handle,
	          file_io_handle,
	          inode,
	          extended_attributes_array,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          extended_attributes_array,
	          &number_of_entries,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 12 );

	/* Test DAG (shared leaf block) rejected cleanly and node_block_tree freed without leak
	 */
	image_data[ 31 ] = 0x01;

	result = libfsxfs_attributes_read_from_inode(
	          io_handle,
	          file_io_handle,
	          inode,
	          extended_attributes_array,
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

	/* Test v5 DAG (0x3ebe branch with two entries -> block 1 with 0x3bee leaf)
	 */
	if( memory_set(
	     image_data,
	     0,
	     sizeof( image_data ) ) == NULL )
	{
		goto on_error;
	}

	io_handle->format_version = 5;

	/* Block 0: v3 block header (56 bytes) + v3 branch header (8 bytes) + 2 entries
	 */
	image_data[ 8 ]  = 0x3e;
	image_data[ 9 ]  = 0xbe;
	image_data[ 56 ] = 0x00;
	image_data[ 57 ] = 0x02;
	image_data[ 58 ] = 0x00;
	image_data[ 59 ] = 0x01;
	image_data[ 68 ] = 0x00;
	image_data[ 69 ] = 0x00;
	image_data[ 70 ] = 0x00;
	image_data[ 71 ] = 0x01;
	image_data[ 76 ] = 0x00;
	image_data[ 77 ] = 0x00;
	image_data[ 78 ] = 0x00;
	image_data[ 79 ] = 0x01;

	/* Block 1: v3 block header (56 bytes) + v3 leaf header (24 bytes), 0 entries
	 */
	image_data[ 512 + 8 ] = 0x3b;
	image_data[ 512 + 9 ] = 0xee;

	result = libfsxfs_attributes_read_from_inode(
	          io_handle,
	          file_io_handle,
	          inode,
	          extended_attributes_array,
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

	/* Test error cases
	 */
	result = libfsxfs_attributes_read_from_inode(
	          NULL,
	          file_io_handle,
	          inode,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_read_from_inode(
	          io_handle,
	          file_io_handle,
	          NULL,
	          extended_attributes_array,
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

	/* Test inode with no attributes fork
	 */
	inode->attributes_fork_offset = 0;

	result = libfsxfs_attributes_read_from_inode(
	          io_handle,
	          file_io_handle,
	          inode,
	          extended_attributes_array,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	          &extended_attributes_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( extended_attributes_array != NULL )
	{
		libcdata_array_free(
		 &extended_attributes_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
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

/* Tests the libfsxfs_attributes_get_value_data_stream function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_attributes_get_value_data_stream(
     void )
{
	uint8_t value_data[ 8 ] = { 't', 'e', 's', 't', 'v', 'a', 'l', '1' };

	libcerror_error_t *error                      = NULL;
	libfdata_stream_t *data_stream                = NULL;
	libfsxfs_attribute_values_t *attribute_values = NULL;
	libfsxfs_extent_t *extent                     = NULL;
	libfsxfs_inode_t *inode                       = NULL;
	libfsxfs_io_handle_t *io_handle               = NULL;
	off64_t segment_offset                        = 0;
	size64_t segment_size                         = 0;
	uint32_t segment_flags                        = 0;
	int result                                    = 0;
	int segment_file_index                        = 0;

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version                       = 4;
	io_handle->block_size                           = 512;
	io_handle->allocation_group_size                = 16;
	io_handle->number_of_relative_block_number_bits = 31;

	result = libfsxfs_inode_initialize(
	          &inode,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attribute_values_set_value_data(
	          attribute_values,
	          value_data,
	          8,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test local attribute value data stream
	 */
	result = libfsxfs_attributes_get_value_data_stream(
	          io_handle,
	          inode,
	          attribute_values,
	          &data_stream,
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

	/* Test remote attribute value with number_of_relative_block_number_bits == 31
	 */
	result = fsxfs_test_attributes_append_extent(
	          inode,
	          1,
	          2,
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	attribute_values->value_data_block_number = 1;
	attribute_values->value_data_size         = 128;

	result = libfsxfs_attributes_get_value_data_stream(
	          io_handle,
	          inode,
	          attribute_values,
	          &data_stream,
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

	/* Test remote attribute value with overflowing physical_block_number
	 */
	result = libfsxfs_inode_get_attributes_extent_by_index(
	          inode,
	          0,
	          &extent,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test remote attribute value with bit 31 set in allocation_group_index (must stay positive)
	 */
	io_handle->number_of_relative_block_number_bits = 12;
	io_handle->allocation_group_size                = 4096;
	extent->physical_block_number                   = (uint64_t) 0x80000000ULL << 12;

	result = libfsxfs_attributes_get_value_data_stream(
	          io_handle,
	          inode,
	          attribute_values,
	          &data_stream,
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

	/* Test remote attribute value with overflowing physical_block_number (> INT64_MAX)
	 */
	io_handle->allocation_group_size                = 0x40000000UL;
	io_handle->number_of_relative_block_number_bits = 30;
	extent->physical_block_number                   = (uint64_t) 0x80000000ULL << 30;

	result = libfsxfs_attributes_get_value_data_stream(
	          io_handle,
	          inode,
	          attribute_values,
	          &data_stream,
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

	/* Test error cases
	 */
	result = libfsxfs_attributes_get_value_data_stream(
	          NULL,
	          inode,
	          attribute_values,
	          &data_stream,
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

	result = libfsxfs_attributes_get_value_data_stream(
	          io_handle,
	          inode,
	          NULL,
	          &data_stream,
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

	result = libfsxfs_attributes_get_value_data_stream(
	          io_handle,
	          inode,
	          attribute_values,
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

	/* Clean up
	 */
	result = libfsxfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( attribute_values != NULL )
	{
		libfsxfs_attribute_values_free(
		 &attribute_values,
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
	 "libfsxfs_attributes_read_branch_values",
	 fsxfs_test_attributes_read_branch_values );

	FSXFS_TEST_RUN(
	 "libfsxfs_attributes_read_leaf_values",
	 fsxfs_test_attributes_read_leaf_values );

	FSXFS_TEST_RUN(
	 "libfsxfs_attributes_read_from_block",
	 fsxfs_test_attributes_read_from_block );

	FSXFS_TEST_RUN(
	 "libfsxfs_attributes_read_from_inode",
	 fsxfs_test_attributes_read_from_inode );

	FSXFS_TEST_RUN(
	 "libfsxfs_attributes_get_value_data_stream",
	 fsxfs_test_attributes_get_value_data_stream );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
