/*
 * Library block_tree type test program
 *
 * Copyright (C) 2021-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_block_descriptor.h"
#include "../libfsxfs/libfsxfs_block_tree.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_block_tree_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_block_tree_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	libfsxfs_block_tree_t *block_tree = NULL;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libfsxfs_block_tree_initialize(
	          &block_tree,
	          65536,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "block_tree",
	 block_tree );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_block_tree_free(
	          &block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "block_tree",
	 block_tree );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_block_tree_initialize(
	          NULL,
	          65536,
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

	block_tree = (libfsxfs_block_tree_t *) 0x12345678UL;

	result = libfsxfs_block_tree_initialize(
	          &block_tree,
	          65536,
	          512,
	          &error );

	block_tree = NULL;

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
	if( block_tree != NULL )
	{
		libfsxfs_block_tree_free(
		 &block_tree,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_block_tree_free function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_block_tree_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libfsxfs_block_tree_free(
	          NULL,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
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

/* Tests block descriptor insertion, lookup, and duplicate detection
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_block_tree_check_if_block_first_read(
     void )
{
	libcerror_error_t *error                      = NULL;
	libfsxfs_block_descriptor_t *block_descriptor = NULL;
	libfsxfs_block_tree_t *block_tree             = NULL;
	off64_t block_offset                          = 0;
	int result                                    = 0;

	/* Use a multi-level tree (size > 256 * leaf_value_size)
	 */
	result = libfsxfs_block_tree_initialize(
	          &block_tree,
	          1024 * 1024,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Lookup before insert returns 0
	 */
	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          block_tree,
	          1024,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* First read of block 2 at offset 1024 succeeds
	 */
	result = libfsxfs_block_tree_check_if_block_first_read(
	          block_tree,
	          2,
	          1024,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Lookup after insert returns 1
	 */
	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          block_tree,
	          1024,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "block_descriptor",
	 block_descriptor );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "block_descriptor->block_number",
	 block_descriptor->block_number,
	 (uint64_t) 2 );

	/* Second read at same offset fails (-1)
	 */
	result = libfsxfs_block_tree_check_if_block_first_read(
	          block_tree,
	          2,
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

	/* Error cases for get_block_descriptor_by_offset
	 */
	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          NULL,
	          1024,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          block_tree,
	          1024,
	          NULL,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          block_tree,
	          1024,
	          &block_descriptor,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_free(
	          &block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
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
	if( block_tree != NULL )
	{
		libfsxfs_block_tree_free(
		 &block_tree,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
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
	 "libfsxfs_block_tree_initialize",
	 fsxfs_test_block_tree_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_block_tree_free",
	 fsxfs_test_block_tree_free );

	FSXFS_TEST_RUN(
	 "libfsxfs_block_tree_check_if_block_first_read",
	 fsxfs_test_block_tree_check_if_block_first_read );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
