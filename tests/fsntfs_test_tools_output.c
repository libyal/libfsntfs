/*
 * Tools output functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "fsntfs_test_libcerror.h"
#include "fsntfs_test_macros.h"
#include "fsntfs_test_unused.h"

#include "../fsntfstools/fsntfstools_output.h"

/* Tests the fsntfstools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = fsntfstools_output_initialize(
	          _IONBF,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	return( 0 );
}

/* Tests the fsntfstools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 */
	fsntfstools_output_copyright_fprint(
	 NULL );

	/* Test printing copyright information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_output.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsntfstools_output_copyright_fprint(
	 file_stream );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_output.log" ),
	               FILE_STREAM_OPEN_READ );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSNTFS_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_UNLINK )
	unlink(
	 "fsntfs_test_tools_output.log" );
#endif

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
#if defined( HAVE_UNLINK )
	unlink(
	 "fsntfs_test_tools_output.log" );
#endif
	return( 0 );
}

/* Tests the fsntfstools_output_version_fprint and fsntfstools_output_version_detailed_fprint functions
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream  = NULL;
	size_t read_count  = 0;
	int compare_result = 0;
	int result         = 0;

	/* Test error cases
	 */
	fsntfstools_output_version_fprint(
	 NULL,
	 "fsntfstest" );

	fsntfstools_output_version_fprint(
	 stdout,
	 NULL );

	fsntfstools_output_version_detailed_fprint(
	 NULL,
	 "fsntfstest" );

	fsntfstools_output_version_detailed_fprint(
	 stdout,
	 NULL );

	/* Test printing version information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_output.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsntfstools_output_version_fprint(
	 file_stream,
	 "fsntfstest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_output.log" ),
	               FILE_STREAM_OPEN_READ );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSNTFS_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	compare_result = narrow_string_compare(
	                  buffer,
	                  "fsntfstest",
	                  10 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing detailed version information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_output.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsntfstools_output_version_detailed_fprint(
	 file_stream,
	 "fsntfstest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_output.log" ),
	               FILE_STREAM_OPEN_READ );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSNTFS_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	compare_result = narrow_string_compare(
	                  buffer,
	                  "fsntfstest",
	                  10 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_UNLINK )
	unlink(
	 "fsntfs_test_tools_output.log" );
#endif

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
#if defined( HAVE_UNLINK )
	unlink(
	 "fsntfs_test_tools_output.log" );
#endif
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
	 "fsntfstools_output_initialize",
	 fsntfs_test_tools_output_initialize );

	FSNTFS_TEST_RUN(
	 "fsntfstools_output_copyright_fprint",
	 fsntfs_test_tools_output_copyright_fprint );

	FSNTFS_TEST_RUN(
	 "fsntfstools_output_version_fprint",
	 fsntfs_test_tools_output_version_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
