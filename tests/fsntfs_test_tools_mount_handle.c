/*
 * Tools mount_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "fsntfs_test_functions.h"
#include "fsntfs_test_libcerror.h"
#include "fsntfs_test_macros.h"
#include "fsntfs_test_memory.h"
#include "fsntfs_test_unused.h"

#include "../fsntfstools/mount_file_entry.h"
#include "../fsntfstools/mount_handle.h"

/* Tests the mount_handle_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_mount_handle_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases (positive, explicit +, negative)
	 */
	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "4096" ),
	          5,
	          &value_64bit,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 4096 );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+123" ),
	          5,
	          &value_64bit,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 123 );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-1" ),
	          3,
	          &value_64bit,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          5,
	          &value_64bit,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "4096" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "4096" ),
	          5,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123456789012345678901234" ),
	          25,
	          &value_64bit,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12a4" ),
	          5,
	          &value_64bit,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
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
	return( 0 );
}

/* Tests the mount_handle_initialize and mount_handle_free functions
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_FSNTFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = mount_handle_initialize(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSNTFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		fsntfs_test_memset_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( fsntfs_test_memset_attempts_before_fail != -1 )
		{
			fsntfs_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests mount_handle open, set_offset, signal_abort, get_file_entry_by_path, and close
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_mount_handle_operations(
     void )
{
#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	char temp_filename[ 64 ];
	uint8_t volume_data[ 32768 ];
#endif

	libcerror_error_t *error               = NULL;
	mount_file_entry_t *file_entry         = NULL;
	mount_handle_t *mount_handle           = NULL;
#if defined( WINAPI ) || defined( __MINGW32__ )
	const system_character_t *root_path    = _SYSTEM_STRING( "\\" );
#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	const system_character_t *child_path   = _SYSTEM_STRING( "\\sub\\child.txt" );
	const system_character_t *missing_path = _SYSTEM_STRING( "\\missing.txt" );
	const system_character_t *sub_path     = _SYSTEM_STRING( "\\sub\\" );
#endif
#else
	const system_character_t *root_path    = _SYSTEM_STRING( "/" );
#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	const system_character_t *child_path   = _SYSTEM_STRING( "/sub/child.txt" );
	const system_character_t *missing_path = _SYSTEM_STRING( "/missing.txt" );
	const system_character_t *sub_path     = _SYSTEM_STRING( "/sub/" );
#endif
#endif
	int result                             = 0;
#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int temp_file_created                  = 0;
#endif

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort and set_offset
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "invalid" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Error cases for open, close, get_file_entry_by_path
	 */
	result = mount_handle_open(
	          NULL,
	          _SYSTEM_STRING( "test" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "/nonexistent/path/ntfs.raw" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          root_path,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )

	result = fsntfs_test_build_synthetic_ntfs_volume(
	          volume_data,
	          32768 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsntfs_test_create_temp_file(
	          temp_filename,
	          64,
	          volume_data,
	          32768,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	temp_file_created = 1;

	result = mount_handle_open(
	          mount_handle,
	          temp_filename,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test root path, nested path, trailing slash, and missing path
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          root_path,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          sub_path,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          child_path,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          missing_path,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	unlink(
	 temp_filename );

	temp_file_created = 0;

#endif /* defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( temp_file_created != 0 )
	{
		unlink(
		 temp_filename );
	}
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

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
	FSNTFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSNTFS_TEST_UNREFERENCED_PARAMETER( argv )

	FSNTFS_TEST_RUN(
	 "mount_handle_system_string_copy_from_64_bit_in_decimal",
	 fsntfs_test_tools_mount_handle_system_string_copy_from_64_bit_in_decimal );

	FSNTFS_TEST_RUN(
	 "mount_handle_initialize",
	 fsntfs_test_tools_mount_handle_initialize );

	FSNTFS_TEST_RUN(
	 "mount_handle_operations",
	 fsntfs_test_tools_mount_handle_operations );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
