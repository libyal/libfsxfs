/*
 * Library inode type test program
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
#include "../libfsxfs/libfsxfs_extent.h"
#include "../libfsxfs/libfsxfs_inode.h"
#include "../libfsxfs/libfsxfs_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Helper to build a valid 256-byte v2 regular file inode with 1 extent
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_build_v2_data(
     uint8_t *inode_data,
     size_t inode_data_size )
{
	if( inode_data_size < 256 )
	{
		return( 0 );
	}
	if( memory_set(
	     inode_data,
	     0,
	     inode_data_size ) == NULL )
	{
		return( 0 );
	}
	/* Signature "IN"
	 */
	inode_data[ 0 ] = 'I';
	inode_data[ 1 ] = 'N';
	/* File mode: regular file 0100644 (0x81a4)
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( inode_data[ 2 ] ),
	 0x81a4 );
	/* Format version = 2, fork_type = EXTENTS (2)
	 */
	inode_data[ 4 ] = 2;
	inode_data[ 5 ] = LIBFSXFS_FORK_TYPE_EXTENTS;
	/* Owner = 1000, group = 1001, links = 3
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 8 ] ),
	 1000 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 12 ] ),
	 1001 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 16 ] ),
	 3 );
	/* Access time (offset 32), modification time (40), change time (48)
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 32 ] ),
	 1700000000 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 36 ] ),
	 123 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 40 ] ),
	 1700000010 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 44 ] ),
	 456 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 48 ] ),
	 1700000020 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 52 ] ),
	 789 );
	/* Data size = 1024 (offset 56), number_of_blocks = 2 (offset 64)
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 56 ] ),
	 (uint64_t) 1024 );
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 64 ] ),
	 (uint64_t) 2 );
	/* Number of data extents = 1 (offset 76)
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 76 ] ),
	 1 );
	/* Number of attributes extents = 1 (offset 80), fork offset = 4 (32 bytes -> offset 132), fork type = EXTENTS
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( inode_data[ 80 ] ),
	 1 );
	inode_data[ 82 ] = 4;
	inode_data[ 83 ] = LIBFSXFS_FORK_TYPE_EXTENTS;
	/* Data extent 0 at offset 100 (sizeof(fsxfs_inode_v2_t) = 100):
	 * logical=0, physical=4, blocks=2
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 100 + 8 ] ),
	 (uint64_t) ( ( (uint64_t) 4 << 21 ) | 2 ) );
	/* Attributes extent 0 at offset 132: logical=0, physical=8, blocks=1
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 132 + 8 ] ),
	 (uint64_t) ( ( (uint64_t) 8 << 21 ) | 1 ) );

	return( 1 );
}

/* Tests the libfsxfs_inode_initialize and libfsxfs_inode_free functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsxfs_inode_t *inode         = NULL;
	int result                      = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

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

	/* Test error cases
	 */
	result = libfsxfs_inode_initialize(
	          NULL,
	          256,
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

	result = libfsxfs_inode_initialize(
	          &inode,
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

	inode = (libfsxfs_inode_t *) 0x12345678UL;

	result = libfsxfs_inode_initialize(
	          &inode,
	          256,
	          &error );

	inode = NULL;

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

		result = libfsxfs_inode_initialize(
		          &inode,
		          256,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( inode != NULL )
			{
				libfsxfs_inode_free(
				 &inode,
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
			 "inode",
			 inode );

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

		result = libfsxfs_inode_initialize(
		          &inode,
		          256,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( inode != NULL )
			{
				libfsxfs_inode_free(
				 &inode,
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
			 "inode",
			 inode );

			FSXFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	result = libfsxfs_inode_free(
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
	if( inode != NULL )
	{
		libfsxfs_inode_free(
		 &inode,
		 NULL );
	}
	return( 0 );
}

/* Tests libfsxfs_inode_read_data, read_file_io_handle, and all getters
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_read_and_getters(
     void )
{
	uint8_t inode_data[ 512 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsxfs_extent_t *extent        = NULL;
	libfsxfs_inode_t *inode          = NULL;
	libfsxfs_io_handle_t *io_handle  = NULL;
	uint64_t data_size               = 0;
	int64_t posix_time               = 0;
	uint32_t group_identifier        = 0;
	uint32_t major_device_number     = 0;
	uint32_t minor_device_number     = 0;
	uint32_t number_of_links         = 0;
	uint32_t owner_identifier        = 0;
	uint32_t device_identifier       = 0;
	uint16_t file_mode               = 0;
	int number_of_extents            = 0;
	int result                       = 0;

	result = fsxfs_test_inode_build_v2_data(
	          inode_data,
	          256 );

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

	io_handle->format_version = 4;
	io_handle->block_size     = 512;
	io_handle->inode_size     = 256;

	result = libfsxfs_inode_initialize(
	          &inode,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          inode_data,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_read_file_io_handle(
	          inode,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test getters on v2 inode
	 */
	result = libfsxfs_inode_get_file_mode(
	          inode,
	          &file_mode,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) 0x81a4 );

	result = libfsxfs_inode_get_owner_identifier(
	          inode,
	          &owner_identifier,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT32(
	 "owner_identifier",
	 owner_identifier,
	 (uint32_t) 1000 );

	result = libfsxfs_inode_get_group_identifier(
	          inode,
	          &group_identifier,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT32(
	 "group_identifier",
	 group_identifier,
	 (uint32_t) 1001 );

	result = libfsxfs_inode_get_number_of_links(
	          inode,
	          &number_of_links,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_links",
	 number_of_links,
	 (uint32_t) 3 );

	result = libfsxfs_inode_get_data_size(
	          inode,
	          &data_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "data_size",
	 data_size,
	 (uint64_t) 1024 );

	result = libfsxfs_inode_get_access_time(
	          inode,
	          &posix_time,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "access_time",
	 posix_time,
	 (int64_t) 1700000000000000123LL );

	result = libfsxfs_inode_get_modification_time(
	          inode,
	          &posix_time,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "modification_time",
	 posix_time,
	 (int64_t) 1700000010000000456LL );

	result = libfsxfs_inode_get_inode_change_time(
	          inode,
	          &posix_time,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "inode_change_time",
	 posix_time,
	 (int64_t) 1700000020000000789LL );

	result = libfsxfs_inode_get_creation_time(
	          inode,
	          &posix_time,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_inode_get_device_identifier(
	          inode,
	          &device_identifier,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_inode_get_device_number(
	          inode,
	          &major_device_number,
	          &minor_device_number,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_inode_get_number_of_data_extents(
	          inode,
	          &number_of_extents,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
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

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	result = libfsxfs_inode_get_number_of_attributes_extents(
	          inode,
	          &number_of_extents,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 1 );

	extent = NULL;

	result = libfsxfs_inode_get_attributes_extent_by_index(
	          inode,
	          0,
	          &extent,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	/* Test invalid signature error case
	 */
	inode_data[ 0 ] = 'X';

	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          inode_data,
	          256,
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

	/* Test NULL argument error cases
	 */
	result = libfsxfs_inode_read_data(
	          NULL,
	          io_handle,
	          inode_data,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_file_mode(
	          NULL,
	          &file_mode,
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
	 "libfsxfs_inode_initialize",
	 fsxfs_test_inode_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_inode_read_and_getters",
	 fsxfs_test_inode_read_and_getters );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
