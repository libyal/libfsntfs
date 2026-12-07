/*
 * Library path_hint type test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsntfs_test_libcdata.h"
#include "fsntfs_test_libcerror.h"
#include "fsntfs_test_libfsntfs.h"
#include "fsntfs_test_macros.h"
#include "fsntfs_test_memory.h"
#include "fsntfs_test_unused.h"

#include "../libfsntfs/libfsntfs_path_hint.h"

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

/* Tests the libfsntfs_path_hint_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_path_hint_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	libfsntfs_path_hint_t *path_hint = NULL;
	int result                       = 0;

#if defined( HAVE_FSNTFS_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = libfsntfs_path_hint_initialize(
	          &path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "path_hint",
	 path_hint );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_path_hint_free(
	          &path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "path_hint",
	 path_hint );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_path_hint_initialize(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	path_hint = (libfsntfs_path_hint_t *) 0x12345678UL;

	result = libfsntfs_path_hint_initialize(
	          &path_hint,
	          &error );

	path_hint = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSNTFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsntfs_path_hint_initialize with malloc failing
		 */
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = libfsntfs_path_hint_initialize(
		          &path_hint,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( path_hint != NULL )
			{
				libfsntfs_path_hint_free(
				 &path_hint,
				 NULL );
			}
		}
		else
		{
			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSNTFS_TEST_ASSERT_IS_NULL(
			 "path_hint",
			 path_hint );

			FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libfsntfs_path_hint_initialize with memset failing
		 */
		fsntfs_test_memset_attempts_before_fail = test_number;

		result = libfsntfs_path_hint_initialize(
		          &path_hint,
		          &error );

		if( fsntfs_test_memset_attempts_before_fail != -1 )
		{
			fsntfs_test_memset_attempts_before_fail = -1;

			if( path_hint != NULL )
			{
				libfsntfs_path_hint_free(
				 &path_hint,
				 NULL );
			}
		}
		else
		{
			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSNTFS_TEST_ASSERT_IS_NULL(
			 "path_hint",
			 path_hint );

			FSNTFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSNTFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( path_hint != NULL )
	{
		libfsntfs_path_hint_free(
		 &path_hint,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsntfs_path_hint_free function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_path_hint_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsntfs_path_hint_free(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_path_hint_compare_by_file_reference function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_path_hint_compare_by_file_reference(
     void )
{
	libcerror_error_t *error                = NULL;
	libfsntfs_path_hint_t *first_path_hint  = NULL;
	libfsntfs_path_hint_t *second_path_hint = NULL;
	int result                              = 0;

	/* Initialize test
	 */
	result = libfsntfs_path_hint_initialize(
	          &first_path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "first_path_hint",
	 first_path_hint );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_path_hint_initialize(
	          &second_path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "second_path_hint",
	 second_path_hint );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	first_path_hint->file_reference  = ( (uint64_t) 1 << 48 ) | 5;
	second_path_hint->file_reference = ( (uint64_t) 1 << 48 ) | 5;

	result = libfsntfs_path_hint_compare_by_file_reference(
	          first_path_hint,
	          second_path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBCDATA_COMPARE_EQUAL );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	first_path_hint->file_reference  = ( (uint64_t) 1 << 48 ) | 4;
	second_path_hint->file_reference = ( (uint64_t) 1 << 48 ) | 5;

	result = libfsntfs_path_hint_compare_by_file_reference(
	          first_path_hint,
	          second_path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBCDATA_COMPARE_LESS );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	first_path_hint->file_reference  = ( (uint64_t) 1 << 48 ) | 6;
	second_path_hint->file_reference = ( (uint64_t) 1 << 48 ) | 5;

	result = libfsntfs_path_hint_compare_by_file_reference(
	          first_path_hint,
	          second_path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBCDATA_COMPARE_GREATER );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	first_path_hint->file_reference  = ( (uint64_t) 1 << 48 ) | 5;
	second_path_hint->file_reference = ( (uint64_t) 2 << 48 ) | 5;

	result = libfsntfs_path_hint_compare_by_file_reference(
	          first_path_hint,
	          second_path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBCDATA_COMPARE_LESS );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	first_path_hint->file_reference  = ( (uint64_t) 3 << 48 ) | 5;
	second_path_hint->file_reference = ( (uint64_t) 2 << 48 ) | 5;

	result = libfsntfs_path_hint_compare_by_file_reference(
	          first_path_hint,
	          second_path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBCDATA_COMPARE_GREATER );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_path_hint_compare_by_file_reference(
	          NULL,
	          second_path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_path_hint_compare_by_file_reference(
	          first_path_hint,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsntfs_path_hint_free(
	          &second_path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "second_path_hint",
	 second_path_hint );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_path_hint_free(
	          &first_path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "first_path_hint",
	 first_path_hint );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( second_path_hint != NULL )
	{
		libfsntfs_path_hint_free(
		 &second_path_hint,
		 NULL );
	}
	if( first_path_hint != NULL )
	{
		libfsntfs_path_hint_free(
		 &first_path_hint,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsntfs_path_hint_get_utf8_path_size function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_path_hint_get_utf8_path_size(
     libfsntfs_path_hint_t *path_hint )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_path_hint_get_utf8_path_size(
	          path_hint,
	          &utf8_string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 10 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_path_hint_get_utf8_path_size(
	          NULL,
	          &utf8_string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_path_hint_get_utf8_path_size(
	          path_hint,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_path_hint_get_utf8_path function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_path_hint_get_utf8_path(
     libfsntfs_path_hint_t *path_hint )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_path_hint_get_utf8_path(
	          path_hint,
	          utf8_string,
	          64,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          (char *) utf8_string,
	          "\\test.txt",
	          10 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfsntfs_path_hint_get_utf8_path(
	          NULL,
	          utf8_string,
	          64,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_path_hint_get_utf8_path(
	          path_hint,
	          NULL,
	          64,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_path_hint_get_utf8_path(
	          path_hint,
	          utf8_string,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_path_hint_get_utf16_path_size function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_path_hint_get_utf16_path_size(
     libfsntfs_path_hint_t *path_hint )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_path_hint_get_utf16_path_size(
	          path_hint,
	          &utf16_string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 10 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_path_hint_get_utf16_path_size(
	          NULL,
	          &utf16_string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_path_hint_get_utf16_path_size(
	          path_hint,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_path_hint_get_utf16_path function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_path_hint_get_utf16_path(
     libfsntfs_path_hint_t *path_hint )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_path_hint_get_utf16_path(
	          path_hint,
	          utf16_string,
	          64,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_path_hint_get_utf16_path(
	          NULL,
	          utf16_string,
	          64,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_path_hint_get_utf16_path(
	          path_hint,
	          NULL,
	          64,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_path_hint_get_utf16_path(
	          path_hint,
	          utf16_string,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

#endif /* defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FSNTFS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSNTFS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSNTFS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSNTFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )
	libcerror_error_t *error         = NULL;
	libfsntfs_path_hint_t *path_hint = NULL;
	int result                       = 0;
#endif

	FSNTFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSNTFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

	FSNTFS_TEST_RUN(
	 "libfsntfs_path_hint_initialize",
	 fsntfs_test_path_hint_initialize );

	FSNTFS_TEST_RUN(
	 "libfsntfs_path_hint_free",
	 fsntfs_test_path_hint_free );

	FSNTFS_TEST_RUN(
	 "libfsntfs_path_hint_compare_by_file_reference",
	 fsntfs_test_path_hint_compare_by_file_reference );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize path_hint for tests
	 */
	result = libfsntfs_path_hint_initialize(
	          &path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "path_hint",
	 path_hint );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	path_hint->path = (uint8_t *) memory_allocate(
	                               sizeof( uint8_t ) * 10 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "path_hint->path",
	 path_hint->path );

	if( memory_copy(
	     path_hint->path,
	     "\\test.txt",
	     10 ) == NULL )
	{
		goto on_error;
	}

	path_hint->path_size = 10;

	FSNTFS_TEST_RUN_WITH_ARGS(
	 "libfsntfs_path_hint_get_utf8_path_size",
	 fsntfs_test_path_hint_get_utf8_path_size,
	 path_hint );

	FSNTFS_TEST_RUN_WITH_ARGS(
	 "libfsntfs_path_hint_get_utf8_path",
	 fsntfs_test_path_hint_get_utf8_path,
	 path_hint );

	FSNTFS_TEST_RUN_WITH_ARGS(
	 "libfsntfs_path_hint_get_utf16_path_size",
	 fsntfs_test_path_hint_get_utf16_path_size,
	 path_hint );

	FSNTFS_TEST_RUN_WITH_ARGS(
	 "libfsntfs_path_hint_get_utf16_path",
	 fsntfs_test_path_hint_get_utf16_path,
	 path_hint );

	/* Clean up
	 */
	result = libfsntfs_path_hint_free(
	          &path_hint,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "path_hint",
	 path_hint );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( path_hint != NULL )
	{
		libfsntfs_path_hint_free(
		 &path_hint,
		 NULL );
	}
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT ) */
}

