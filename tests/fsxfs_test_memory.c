/*
 * Memory allocation functions for testing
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

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define FSXFS_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( FSXFS_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef FSXFS_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "fsxfs_test_memory.h"

#if defined( HAVE_FSXFS_TEST_MEMORY )

static void *(*fsxfs_test_real_malloc)(size_t) = NULL;
int fsxfs_test_malloc_attempts_before_fail     = -1;

/* Custom malloc for testing memory error cases
 * Note this function might fail if compiled with optimization
 * Returns a pointer to newly allocated data or NULL
 */
void *malloc(
       size_t size )
{
	void *ptr = NULL;

	if( fsxfs_test_real_malloc == NULL )
	{
		fsxfs_test_real_malloc = dlsym(
		                          RTLD_NEXT,
		                          "malloc" );

		if( fsxfs_test_real_malloc == NULL )
		{
			return( NULL );
		}
	}
	if( fsxfs_test_malloc_attempts_before_fail == 0 )
	{
		fsxfs_test_malloc_attempts_before_fail = -1;

		return( NULL );
	}
	else if( fsxfs_test_malloc_attempts_before_fail > 0 )
	{
		fsxfs_test_malloc_attempts_before_fail--;
	}
	ptr = fsxfs_test_real_malloc(
	       size );

	return( ptr );
}

static void *(*fsxfs_test_real_memcpy)(void *, const void *, size_t) = NULL;
int fsxfs_test_memcpy_attempts_before_fail                           = -1;

/* Custom memcpy for testing memory error cases
 * Note this function might fail if compiled with optimization and as a shared library
 * Returns a pointer to newly allocated data or NULL
 */
void *memcpy(
       void *destination,
       const void *source,
       size_t size )
{
	if( fsxfs_test_real_memcpy == NULL )
	{
		fsxfs_test_real_memcpy = dlsym(
		                          RTLD_NEXT,
		                          "memcpy" );

		if( fsxfs_test_real_memcpy == NULL )
		{
			return( NULL );
		}
	}
	if( fsxfs_test_memcpy_attempts_before_fail == 0 )
	{
		fsxfs_test_memcpy_attempts_before_fail = -1;

		return( NULL );
	}
	else if( fsxfs_test_memcpy_attempts_before_fail > 0 )
	{
		fsxfs_test_memcpy_attempts_before_fail--;
	}
	destination = fsxfs_test_real_memcpy(
	               destination,
	               source,
	               size );

	return( destination );
}

static void *(*fsxfs_test_real_memset)(void *, int, size_t) = NULL;
int fsxfs_test_memset_attempts_before_fail                  = -1;

/* Custom memset for testing memory error cases
 * Note this function might fail if compiled with optimization and as a shared library
 * Returns a pointer to newly allocated data or NULL
 */
void *memset(
       void *ptr,
       int constant,
       size_t size )
{
	if( fsxfs_test_real_memset == NULL )
	{
		fsxfs_test_real_memset = dlsym(
		                          RTLD_NEXT,
		                          "memset" );

		if( fsxfs_test_real_memset == NULL )
		{
			return( NULL );
		}
	}
	if( fsxfs_test_memset_attempts_before_fail == 0 )
	{
		fsxfs_test_memset_attempts_before_fail = -1;

		return( NULL );
	}
	else if( fsxfs_test_memset_attempts_before_fail > 0 )
	{
		fsxfs_test_memset_attempts_before_fail--;
	}
	ptr = fsxfs_test_real_memset(
	       ptr,
	       constant,
	       size );

	return( ptr );
}

static void *(*fsxfs_test_real_realloc)(void *, size_t) = NULL;
int fsxfs_test_realloc_attempts_before_fail             = -1;

/* Custom realloc for testing memory error cases
 * Note this function might fail if compiled with optimization
 * Returns a pointer to reallocated data or NULL
 */
void *realloc(
       void *ptr,
       size_t size )
{
	if( fsxfs_test_real_realloc == NULL )
	{
		fsxfs_test_real_realloc = dlsym(
		                           RTLD_NEXT,
		                           "realloc" );

		if( fsxfs_test_real_realloc == NULL )
		{
			return( NULL );
		}
	}
	if( fsxfs_test_realloc_attempts_before_fail == 0 )
	{
		fsxfs_test_realloc_attempts_before_fail = -1;

		return( NULL );
	}
	else if( fsxfs_test_realloc_attempts_before_fail > 0 )
	{
		fsxfs_test_realloc_attempts_before_fail--;
	}
	ptr = fsxfs_test_real_realloc(
	       ptr,
	       size );

	return( ptr );
}

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

