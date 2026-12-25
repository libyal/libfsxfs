/*
 * Library directory type test program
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

#include "../libfsxfs/libfsxfs_block_descriptor.h"
#include "../libfsxfs/libfsxfs_block_tree.h"
#include "../libfsxfs/libfsxfs_definitions.h"
#include "../libfsxfs/libfsxfs_directory.h"
#include "../libfsxfs/libfsxfs_directory_entry.h"
#include "../libfsxfs/libfsxfs_extent.h"
#include "../libfsxfs/libfsxfs_inode.h"
#include "../libfsxfs/libfsxfs_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Helper to append a data extent to an inode
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_directory_append_extent(
     libfsxfs_inode_t *inode,
     uint64_t logical_block_number,
     uint64_t physical_block_number,
     uint64_t number_of_blocks,
     libcerror_error_t **error )
{
	libfsxfs_extent_t *extent = NULL;
	int entry_index           = 0;

	if( inode->data_extents_array == NULL )
	{
		if( libcdata_array_initialize(
		     &( inode->data_extents_array ),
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
	     inode->data_extents_array,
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

/* Helper to build a valid 512-byte non-DIRV2 leaf block (0xfeeb) with 1 entry
 */
void fsxfs_test_directory_build_leaf_block(
      uint8_t *block_data,
      uint64_t inode_number,
      const char *name,
      uint8_t name_size )
{
	if( memory_set(
	     block_data,
	     0,
	     512 ) == NULL )
	{
		return;
	}

	/* Block header v1 (12 bytes): signature = 0xfeeb
	 */
	block_data[ 8 ] = 0xfe;
	block_data[ 9 ] = 0xeb;

	/* Directory leaf block header v1 (20 bytes at offset 12):
	 * number_of_entries = 1
	 */
	block_data[ 12 ] = 0x00;
	block_data[ 13 ] = 0x01;

	/* Leaf entry 0 (8 bytes at offset 32): values_offset = 64, name_size
	 */
	block_data[ 36 ] = 0x00;
	block_data[ 37 ] = 0x40;
	block_data[ 38 ] = name_size;

	/* Value at offset 64: 8-byte inode_number + name
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( block_data[ 64 ] ),
	 inode_number );

	if( memory_copy(
	     &( block_data[ 72 ] ),
	     name,
	     (size_t) name_size ) == NULL )
	{
		return;
	}
}

/* Helper to build a valid 1024-byte DIRV2 data block (XD2D) with 1 entry
 */
void fsxfs_test_directory_build_xd2d_block(
      uint8_t *block_data,
      uint64_t inode_number,
      char name_char )
{
	if( memory_set(
	     block_data,
	     0,
	     1024 ) == NULL )
	{
		return;
	}

	/* Signature "XD2D"
	 */
	block_data[ 0 ] = 'X';
	block_data[ 1 ] = 'D';
	block_data[ 2 ] = '2';
	block_data[ 3 ] = 'D';

	/* Entry at offset 16 (16 bytes): inode_number, name_size = 1, name, pad, tag
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( block_data[ 16 ] ),
	 inode_number );

	block_data[ 24 ] = 1;
	block_data[ 25 ] = (uint8_t) name_char;
	block_data[ 30 ] = 0x00;
	block_data[ 31 ] = 0x10;

	/* Free region covering remaining 992 bytes (0x03e0) at offset 32
	 */
	block_data[ 32 ] = 0xff;
	block_data[ 33 ] = 0xff;
	block_data[ 34 ] = 0x03;
	block_data[ 35 ] = 0xe0;
}

/* Tests the libfsxfs_directory_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_directory_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsxfs_directory_t *directory = NULL;
	int result                      = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfsxfs_directory_initialize(
	          &directory,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory",
	 directory );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_directory_free(
	          &directory,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "directory",
	 directory );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_directory_initialize(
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

	directory = (libfsxfs_directory_t *) 0x12345678UL;

	result = libfsxfs_directory_initialize(
	          &directory,
	          &error );

	directory = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = libfsxfs_directory_initialize(
		          &directory,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( directory != NULL )
			{
				libfsxfs_directory_free(
				 &directory,
				 NULL );
			}
		}
		else
		{
			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSXFS_TEST_ASSERT_IS_NULL(
			 "directory",
			 directory );

			FSXFS_TEST_ASSERT_IS_NOT_NULL(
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
		fsxfs_test_memset_attempts_before_fail = test_number;

		result = libfsxfs_directory_initialize(
		          &directory,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( directory != NULL )
			{
				libfsxfs_directory_free(
				 &directory,
				 NULL );
			}
		}
		else
		{
			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSXFS_TEST_ASSERT_IS_NULL(
			 "directory",
			 directory );

			FSXFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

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
	if( directory != NULL )
	{
		libfsxfs_directory_free(
		 &directory,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_directory_free function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_directory_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libfsxfs_directory_free(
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

/* Tests non-DIRV2 DA-node directory parsing, recursion depth limit, and integer safety
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_directory_read_from_block(
     void )
{
	uint8_t *chain_image                        = NULL;
	libbfio_handle_t *file_io_handle            = NULL;
	libcdata_array_t *entries_array             = NULL;
	libcerror_error_t *error                    = NULL;
	libfsxfs_block_tree_t *node_block_tree      = NULL;
	libfsxfs_directory_entry_t *directory_entry = NULL;
	libfsxfs_extent_t *extent                   = NULL;
	libfsxfs_inode_t *inode                     = NULL;
	libfsxfs_io_handle_t *io_handle             = NULL;
	size_t chain_image_size                     = 0;
	uint32_t block_index                        = 0;
	uint32_t chain_length                       = LIBFSXFS_MAXIMUM_RECURSION_DEPTH + 10;
	int number_of_entries                       = 0;
	int result                                  = 0;

	/* Allocate image with chain_length + 1 blocks of 512 bytes:
	 * Blocks 0 .. chain_length - 1 are 0xfebe branch blocks pointing to block i + 1
	 * Block chain_length is a valid 0xfeeb leaf block
	 */
	chain_image_size = (size_t) ( chain_length + 1 ) * 512;
	chain_image      = (uint8_t *) memory_allocate(
	                                chain_image_size );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "chain_image",
	 chain_image );

	if( memory_set(
	     chain_image,
	     0,
	     chain_image_size ) == NULL )
	{
		goto on_error;
	}

	for( block_index = 0;
	     block_index < chain_length;
	     block_index++ )
	{
		chain_image[ ( block_index * 512 ) + 8 ]  = 0xfe;
		chain_image[ ( block_index * 512 ) + 9 ]  = 0xbe;
		chain_image[ ( block_index * 512 ) + 12 ] = 0x00;
		chain_image[ ( block_index * 512 ) + 13 ] = 0x01;
		chain_image[ ( block_index * 512 ) + 14 ] = 0x00;
		chain_image[ ( block_index * 512 ) + 15 ] = 0x01;

		byte_stream_copy_from_uint32_big_endian(
		 &( chain_image[ ( block_index * 512 ) + 20 ] ),
		 block_index + 1 );
	}
	fsxfs_test_directory_build_leaf_block(
	 &( chain_image[ chain_length * 512 ] ),
	 100,
	 "leaf.txt",
	 8 );

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->volume_size                          = (size64_t) chain_image_size;
	io_handle->format_version                       = 4;
	io_handle->block_size                           = 512;
	io_handle->allocation_group_size                = 1024;
	io_handle->inode_size                           = 256;
	io_handle->number_of_relative_block_number_bits = 10;

	result = libfsxfs_inode_initialize(
	          &inode,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsxfs_test_directory_append_extent(
	          inode,
	          0,
	          0,
	          (uint64_t) ( chain_length + 1 ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          chain_image,
	          chain_image_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &entries_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test valid shallow chain (starting 1 block before leaf -> depth 1)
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

	result = libfsxfs_directory_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          chain_length - 1,
	          entries_array,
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
	          entries_array,
	          &number_of_entries,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          entries_array,
	          0,
	          (intptr_t **) &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "directory_entry->inode_number",
	 directory_entry->inode_number,
	 (uint64_t) 100 );

	result = libfsxfs_block_tree_free(
	          &node_block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test deep chain exceeding LIBFSXFS_MAXIMUM_RECURSION_DEPTH is rejected cleanly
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

	result = libfsxfs_directory_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          0,
	          entries_array,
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

	/* Test number_of_relative_block_number_bits == 31 (no UBSan signed shift)
	 */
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

	result = libfsxfs_directory_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          chain_length,
	          entries_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test large physical_block_number with bit 31 set after shift and > UINT32_MAX
	 */
	result = libfsxfs_inode_get_data_extent_by_index(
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

	result = libfsxfs_directory_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          0,
	          entries_array,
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

	extent->physical_block_number = (uint64_t) 0x100000001ULL << 12;

	result = libfsxfs_directory_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          0,
	          entries_array,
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

	/* Test block_offset arithmetic overflowing INT64_MAX
	 */
	io_handle->number_of_relative_block_number_bits = 12;
	io_handle->allocation_group_size                = 0x40000000U;
	extent->physical_block_number                   = (uint64_t) 0x00100000ULL << 12;

	result = libfsxfs_directory_read_from_block(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          0,
	          entries_array,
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
	          &entries_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_directory_entry_free,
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

	memory_free(
	 chain_image );

	chain_image = NULL;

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
	if( entries_array != NULL )
	{
		libcdata_array_free(
		 &entries_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_directory_entry_free,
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
	if( chain_image != NULL )
	{
		memory_free(
		 chain_image );
	}
	return( 0 );
}

/* Tests libfsxfs_directory_read_from_block_directory for extent_size underflow and integer safety
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_directory_read_from_block_directory(
     void )
{
	uint8_t image_data[ 2048 ];

	uint8_t utf8_name[ 1 ]                      = { 'a' };
	uint16_t utf16_name[ 1 ]                    = { 'b' };

	libbfio_handle_t *file_io_handle            = NULL;
	libcerror_error_t *error                    = NULL;
	libfsxfs_block_tree_t *node_block_tree      = NULL;
	libfsxfs_directory_t *directory             = NULL;
	libfsxfs_directory_entry_t *directory_entry = NULL;
	libfsxfs_extent_t *extent                   = NULL;
	libfsxfs_inode_t *inode                     = NULL;
	libfsxfs_io_handle_t *io_handle             = NULL;
	int number_of_entries                       = 0;
	int result                                  = 0;

	/* Two adjacent valid 1024-byte XD2D directory blocks (block_size = 512, dir_block_size = 1024):
	 * Directory block 0 at offset 0 (inode 10, name "a")
	 * Directory block 1 at offset 1024 (inode 20, name "b")
	 */
	fsxfs_test_directory_build_xd2d_block(
	 &( image_data[ 0 ] ),
	 10,
	 'a' );

	fsxfs_test_directory_build_xd2d_block(
	 &( image_data[ 1024 ] ),
	 20,
	 'b' );

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->volume_size                          = sizeof( image_data );
	io_handle->format_version                       = 4;
	io_handle->feature_flags                        = LIBFSXFS_FEATURE_FLAG_DIRECTORY_V2;
	io_handle->block_size                           = 512;
	io_handle->directory_block_size                 = 1024;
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

	result = fsxfs_test_directory_append_extent(
	          inode,
	          0,
	          0,
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_get_data_extent_by_index(
	          inode,
	          0,
	          &extent,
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

	/* Case 1: Extent shorter than directory_block_size (1 * 512 < 1024)
	 * Must NOT underflow extent_size and must NOT read outside the extent
	 */
	result = libfsxfs_block_tree_initialize(
	          &node_block_tree,
	          io_handle->volume_size,
	          io_handle->directory_block_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_directory_initialize(
	          &directory,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_directory_read_from_block_directory(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          directory,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          directory->entries_array,
	          &number_of_entries,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 0 );

	result = libfsxfs_block_tree_free(
	          &node_block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Case 2: Extent of 1.5 * directory_block_size (3 * 512 = 1536 bytes)
	 * Must read only directory block 0 (1 entry: inode 10) and NOT underflow on trailing 512 bytes
	 */
	extent->number_of_blocks = 3;

	result = libfsxfs_block_tree_initialize(
	          &node_block_tree,
	          io_handle->volume_size,
	          io_handle->directory_block_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_directory_read_from_block_directory(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          directory,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          directory->entries_array,
	          &number_of_entries,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          directory->entries_array,
	          0,
	          (intptr_t **) &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "directory_entry->inode_number",
	 directory_entry->inode_number,
	 (uint64_t) 10 );

	result = libcdata_array_empty(
	          directory->entries_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_directory_entry_free,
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

	/* Case 3: Multi-directory-block valid extent (4 * 512 = 2048 = 2 directory blocks)
	 * Also exercises number_of_relative_block_number_bits == 31
	 */
	extent->number_of_blocks                        = 4;
	io_handle->number_of_relative_block_number_bits = 31;

	result = libfsxfs_block_tree_initialize(
	          &node_block_tree,
	          io_handle->volume_size,
	          io_handle->directory_block_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_directory_read_from_block_directory(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          directory,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          directory->entries_array,
	          &number_of_entries,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 2 );

	/* Case 4: Name to look up in directory block 0 and in directory block 1
	 */
	directory->utf8_lookup_name   = utf8_name;
	directory->lookup_name_length = 1;

	result = libcdata_array_empty(
	          directory->entries_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_directory_entry_free,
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

	result = libfsxfs_block_tree_initialize(
	          &node_block_tree,
	          io_handle->volume_size,
	          io_handle->directory_block_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_directory_read_from_block_directory(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          directory,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          directory->entries_array,
	          &number_of_entries,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          directory->entries_array,
	          0,
	          (intptr_t **) &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "directory_entry->inode_number",
	 directory_entry->inode_number,
	 (uint64_t) 10 );

	directory->utf8_lookup_name  = NULL;
	directory->utf16_lookup_name = utf16_name;

	result = libcdata_array_empty(
	          directory->entries_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_directory_entry_free,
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

	result = libfsxfs_block_tree_initialize(
	          &node_block_tree,
	          io_handle->volume_size,
	          io_handle->directory_block_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_directory_read_from_block_directory(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          directory,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          directory->entries_array,
	          &number_of_entries,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          directory->entries_array,
	          0,
	          (intptr_t **) &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "directory_entry->inode_number",
	 directory_entry->inode_number,
	 (uint64_t) 20 );

	directory->utf16_lookup_name  = NULL;
	directory->lookup_name_length = 0;

	/* Case 5: Invalid directory_block_size < block_size
	 */
	io_handle->directory_block_size = 256;

	result = libfsxfs_directory_read_from_block_directory(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          directory,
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

	/* Case 6: Overflowing physical_block_number and number_of_blocks
	 */
	io_handle->directory_block_size                 = 1024;
	io_handle->number_of_relative_block_number_bits = 30;
	io_handle->allocation_group_size                = 0x40000000UL;
	extent->physical_block_number                   = (uint64_t) 0x80000000ULL << 30;

	result = libfsxfs_directory_read_from_block_directory(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          directory,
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

	io_handle->block_size           = 0x80000001UL;
	io_handle->directory_block_size = 0x80000001UL;
	extent->physical_block_number   = 0;
	extent->number_of_blocks        = UINT32_MAX;

	result = libfsxfs_directory_read_from_block_directory(
	          io_handle,
	          file_io_handle,
	          inode,
	          node_block_tree,
	          directory,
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

	io_handle->block_size           = 512;
	io_handle->directory_block_size = 1024;

	/* Clean up
	 */
	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_directory_free(
	          &directory,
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
	if( directory != NULL )
	{
		libfsxfs_directory_free(
		 &directory,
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

/* Tests libfsxfs_directory_read_file_io_handle and entry lookup functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_directory_read_file_io_handle(
     void )
{
	uint8_t image_data[ 1024 ];
	uint16_t utf16_name[ 4 ] = { 'f', 'i', 'l', 'e' };

	libbfio_handle_t *file_io_handle            = NULL;
	libcerror_error_t *error                    = NULL;
	libfsxfs_directory_t *directory             = NULL;
	libfsxfs_directory_entry_t *directory_entry = NULL;
	libfsxfs_inode_t *inode                     = NULL;
	libfsxfs_io_handle_t *io_handle             = NULL;
	int number_of_entries                       = 0;
	int result                                  = 0;

	fsxfs_test_directory_build_leaf_block(
	 &( image_data[ 0 ] ),
	 42,
	 "file",
	 4 );

	if( memory_set(
	     &( image_data[ 512 ] ),
	     0,
	     512 ) == NULL )
	{
		goto on_error;
	}

	result = libfsxfs_directory_initialize(
	          &directory,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->volume_size                          = sizeof( image_data );
	io_handle->format_version                       = 4;
	io_handle->feature_flags                        = 0;
	io_handle->block_size                           = 512;
	io_handle->directory_block_size                 = 512;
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

	inode->file_mode = LIBFSXFS_FILE_TYPE_DIRECTORY | 0755;
	inode->fork_type = LIBFSXFS_FORK_TYPE_EXTENTS;

	result = fsxfs_test_directory_append_extent(
	          inode,
	          0,
	          0,
	          1,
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

	result = libfsxfs_directory_read_file_io_handle(
	          directory,
	          io_handle,
	          file_io_handle,
	          inode,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_directory_get_number_of_entries(
	          directory,
	          &number_of_entries,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 1 );

	result = libfsxfs_directory_get_entry_by_index(
	          directory,
	          0,
	          &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "directory_entry->inode_number",
	 directory_entry->inode_number,
	 (uint64_t) 42 );

	directory_entry = NULL;

	result = libfsxfs_directory_get_entry_by_utf8_name(
	          directory,
	          (const uint8_t *) "file",
	          4,
	          &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	directory_entry = NULL;

	result = libfsxfs_directory_get_entry_by_utf8_name(
	          directory,
	          (const uint8_t *) "missing",
	          7,
	          &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	directory_entry = NULL;

	result = libfsxfs_directory_get_entry_by_utf16_name(
	          directory,
	          utf16_name,
	          4,
	          &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	/* Test error cases
	 */
	result = libfsxfs_directory_read_file_io_handle(
	          NULL,
	          io_handle,
	          file_io_handle,
	          inode,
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

	result = libfsxfs_directory_read_file_io_handle(
	          directory,
	          NULL,
	          file_io_handle,
	          inode,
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

	result = libfsxfs_directory_read_file_io_handle(
	          directory,
	          io_handle,
	          file_io_handle,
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
	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_directory_free(
	          &directory,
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
	if( directory != NULL )
	{
		libfsxfs_directory_free(
		 &directory,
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
	 "libfsxfs_directory_initialize",
	 fsxfs_test_directory_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_directory_free",
	 fsxfs_test_directory_free );

	FSXFS_TEST_RUN(
	 "libfsxfs_directory_read_from_block",
	 fsxfs_test_directory_read_from_block );

	FSXFS_TEST_RUN(
	 "libfsxfs_directory_read_from_block_directory",
	 fsxfs_test_directory_read_from_block_directory );

	FSXFS_TEST_RUN(
	 "libfsxfs_directory_read_file_io_handle",
	 fsxfs_test_directory_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
