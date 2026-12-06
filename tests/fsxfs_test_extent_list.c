/*
 * Library extent_list functions test program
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

#include "fsxfs_test_libcdata.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_definitions.h"
#include "../libfsxfs/libfsxfs_extent.h"
#include "../libfsxfs/libfsxfs_extent_list.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_extent_list_read_data function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_extent_list_read_data(
     void )
{
	uint8_t data[ 16 ];

	libcdata_array_t *extents_array = NULL;
	libcerror_error_t *error        = NULL;
	libfsxfs_extent_t *extent       = NULL;
	int number_of_extents           = 0;
	int result                      = 0;

	/* One 16-byte extent: logical=0, physical=10, blocks=2
	 */
	if( memory_set(
	     data,
	     0,
	     sizeof( data ) ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint64_big_endian(
	 &( data[ 8 ] ),
	 (uint64_t) ( ( (uint64_t) 10 << 21 ) | 2 ) );

	result = libcdata_array_initialize(
	          &extents_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with add_sparse_extents = 1 and trailing sparse range (number_of_blocks = 5)
	 */
	result = libfsxfs_extent_list_read_data(
	          extents_array,
	          5,
	          1,
	          data,
	          sizeof( data ),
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

	result = libcdata_array_get_entry_by_index(
	          extents_array,
	          1,
	          (intptr_t **) &extent,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "extent->logical_block_number",
	 extent->logical_block_number,
	 (uint64_t) 2 );

	FSXFS_TEST_ASSERT_EQUAL_UINT32(
	 "extent->number_of_blocks",
	 extent->number_of_blocks,
	 (uint32_t) 3 );

	FSXFS_TEST_ASSERT_EQUAL_UINT32(
	 "extent->range_flags",
	 extent->range_flags,
	 (uint32_t) LIBFSXFS_EXTENT_FLAG_IS_SPARSE );

	/* Test with add_sparse_extents = 0 (no trailing sparse extent added)
	 */
	result = libcdata_array_empty(
	          extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_extent_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_extent_list_read_data(
	          extents_array,
	          5,
	          1,
	          data,
	          sizeof( data ),
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	 1 );

	/* Test empty extent list with add_sparse_extents = 1
	 */
	result = libcdata_array_empty(
	          extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_extent_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_extent_list_read_data(
	          extents_array,
	          4,
	          0,
	          data,
	          sizeof( data ),
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	 1 );

	/* Test error cases
	 */
	result = libfsxfs_extent_list_read_data(
	          NULL,
	          5,
	          1,
	          data,
	          sizeof( data ),
	          1,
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

	result = libfsxfs_extent_list_read_data(
	          extents_array,
	          5,
	          1,
	          NULL,
	          sizeof( data ),
	          1,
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

	result = libcdata_array_free(
	          &extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_extent_free,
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
	if( extents_array != NULL )
	{
		libcdata_array_free(
		 &extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_extent_free,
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
	 "libfsxfs_extent_list_read_data",
	 fsxfs_test_extent_list_read_data );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
