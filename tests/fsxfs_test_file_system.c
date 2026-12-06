/*
 * Library file_system type test program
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
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_definitions.h"
#include "../libfsxfs/libfsxfs_directory_entry.h"
#include "../libfsxfs/libfsxfs_file_system.h"
#include "../libfsxfs/libfsxfs_inode.h"
#include "../libfsxfs/libfsxfs_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests libfsxfs_file_system_initialize and libfsxfs_file_system_free
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_system_initialize(
     void )
{
	libcerror_error_t *error            = NULL;
	libfsxfs_file_system_t *file_system = NULL;
	int result                          = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 1;
	int number_of_memset_fail_tests     = 1;
	int test_number                     = 0;
#endif

	result = libfsxfs_file_system_initialize(
	          &file_system,
	          64,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_file_system_free(
	          &file_system,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_file_system_initialize(
	          NULL,
	          64,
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

	file_system = (libfsxfs_file_system_t *) 0x12345678UL;

	result = libfsxfs_file_system_initialize(
	          &file_system,
	          64,
	          &error );

	file_system = NULL;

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

		result = libfsxfs_file_system_initialize(
		          &file_system,
		          64,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				libfsxfs_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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

		result = libfsxfs_file_system_initialize(
		          &file_system,
		          64,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				libfsxfs_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

			FSXFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	result = libfsxfs_file_system_free(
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
	if( file_system != NULL )
	{
		libfsxfs_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests libfsxfs_file_system inode lookup and path resolution
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_system_get_entries(
     void )
{
	uint8_t image_data[ 24576 ];
	uint16_t utf16_path[ 8 ] = { '/', 'f', 'o', 'o', 0 };

	libbfio_handle_t *file_io_handle            = NULL;
	libcerror_error_t *error                    = NULL;
	libfsxfs_directory_entry_t *directory_entry = NULL;
	libfsxfs_file_system_t *file_system         = NULL;
	libfsxfs_inode_t *inode                     = NULL;
	libfsxfs_io_handle_t *io_handle             = NULL;
	uint64_t inode_number                       = 0;
	int result                                  = 0;

	/* Synthetic mini-image (block_size = 512, inode_size = 256, 2 inodes/block):
	 * - Offset 0 (512 bytes): XAGI header pointing to inode B+ tree root at block 2
	 * - Block 2 (offset 1024): IABT leaf with 1 record covering inodes 64..127
	 * - Inode 64 is at offset 64 * 256 = 16384 (root directory with local shortform entry "foo" -> inode 65)
	 * - Inode 65 is at offset 65 * 256 = 16640 (regular file)
	 */
	if( memory_set(
	     image_data,
	     0,
	     sizeof( image_data ) ) == NULL )
	{
		goto on_error;
	}
	/* XAGI at offset 0 (v4): signature="XAGI", version=1, ag_index=0, root_block=2, level=1
	 */
	image_data[ 0 ] = 'X';
	image_data[ 1 ] = 'A';
	image_data[ 2 ] = 'G';
	image_data[ 3 ] = 'I';
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 12 ] ),
	 64 );
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 20 ] ),
	 2 );
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 24 ] ),
	 1 );

	/* IABT leaf at block 2 (offset 1024): record for inodes 64..127
	 */
	image_data[ 1024 + 0 ] = 'I';
	image_data[ 1024 + 1 ] = 'A';
	image_data[ 1024 + 2 ] = 'B';
	image_data[ 1024 + 3 ] = 'T';
	image_data[ 1024 + 7 ] = 1;
	if( memory_set(
	     &( image_data[ 1024 + 8 ] ),
	     0xff,
	     8 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 1024 + 16 ] ),
	 64 );

	/* Root directory inode 64 at offset 16384: v2 directory with local shortform table
	 */
	image_data[ 16384 + 0 ] = 'I';
	image_data[ 16384 + 1 ] = 'N';
	byte_stream_copy_from_uint16_big_endian(
	 &( image_data[ 16384 + 2 ] ),
	 0x41ed );
	image_data[ 16384 + 4 ] = 2;
	image_data[ 16384 + 5 ] = LIBFSXFS_FORK_TYPE_INLINE_DATA;
	/* Shortform directory table at offset 16384 + 100:
	 * header (6 bytes): count=1, i8count=0, parent_inode=64
	 * entry (10 bytes): namelen=3, offset=0x0040, "foo", inode=65 (4 bytes)
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( image_data[ 16384 + 56 ] ),
	 (uint64_t) 16 );
	image_data[ 16384 + 100 ] = 1;
	image_data[ 16384 + 101 ] = 0;
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 16384 + 102 ] ),
	 64 );
	image_data[ 16384 + 106 ] = 3;
	image_data[ 16384 + 107 ] = 0x00;
	image_data[ 16384 + 108 ] = 0x40;
	image_data[ 16384 + 109 ] = 'f';
	image_data[ 16384 + 110 ] = 'o';
	image_data[ 16384 + 111 ] = 'o';
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 16384 + 112 ] ),
	 65 );

	/* File inode 65 at offset 16640: v2 regular file
	 */
	image_data[ 16640 + 0 ] = 'I';
	image_data[ 16640 + 1 ] = 'N';
	byte_stream_copy_from_uint16_big_endian(
	 &( image_data[ 16640 + 2 ] ),
	 0x81a4 );
	image_data[ 16640 + 4 ] = 2;
	image_data[ 16640 + 5 ] = LIBFSXFS_FORK_TYPE_EXTENTS;

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version                       = 4;
	io_handle->feature_flags                        = LIBFSXFS_FEATURE_FLAG_DIRECTORY_V2;
	io_handle->block_size                           = 512;
	io_handle->directory_block_size                 = 512;
	io_handle->inode_size                           = 256;
	io_handle->allocation_group_size                = 64;
	io_handle->number_of_relative_block_number_bits = 6;
	io_handle->number_of_relative_inode_number_bits = 7;

	result = libfsxfs_file_system_initialize(
	          &file_system,
	          64,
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

	/* Read inode information (XAGI)
	 */
	result = libfsxfs_file_system_read_inode_information(
	          file_system,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Look up inode 64 directly
	 */
	result = libfsxfs_file_system_get_inode_by_number(
	          file_system,
	          io_handle,
	          file_io_handle,
	          64,
	          &inode,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "inode",
	 inode );

	result = libfsxfs_inode_free(
	          &inode,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Look up /foo by UTF-8 path
	 */
	result = libfsxfs_file_system_get_directory_entry_by_utf8_path(
	          file_system,
	          io_handle,
	          file_io_handle,
	          (const uint8_t *) "/foo",
	          4,
	          &inode_number,
	          &inode,
	          &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "inode_number",
	 inode_number,
	 (uint64_t) 65 );

	result = libfsxfs_directory_entry_free(
	          &directory_entry,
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

	/* Look up /foo by UTF-16 path
	 */
	result = libfsxfs_file_system_get_directory_entry_by_utf16_path(
	          file_system,
	          io_handle,
	          file_io_handle,
	          utf16_path,
	          4,
	          &inode_number,
	          &inode,
	          &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "inode_number",
	 inode_number,
	 (uint64_t) 65 );

	result = libfsxfs_directory_entry_free(
	          &directory_entry,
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

	/* Look up non-existent path -> returns 0
	 */
	result = libfsxfs_file_system_get_directory_entry_by_utf8_path(
	          file_system,
	          io_handle,
	          file_io_handle,
	          (const uint8_t *) "/missing",
	          8,
	          &inode_number,
	          &inode,
	          &directory_entry,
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
	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_file_system_free(
	          &file_system,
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
	if( directory_entry != NULL )
	{
		libfsxfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( inode != NULL )
	{
		libfsxfs_inode_free(
		 &inode,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsxfs_file_system_free(
		 &file_system,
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
	 "libfsxfs_file_system_initialize",
	 fsxfs_test_file_system_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_file_system_get_entries",
	 fsxfs_test_file_system_get_entries );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
