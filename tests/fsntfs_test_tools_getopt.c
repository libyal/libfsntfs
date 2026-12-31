/*
 * Tools getopt functions test program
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
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "fsntfs_test_macros.h"
#include "fsntfs_test_unused.h"

#include "../fsntfstools/fsntfstools_getopt.h"

/* The test options used by the tests
 */
static const fsntfstools_option_t fsntfs_test_tools_getopt_options[] =
{
	{ 'o', "offset", "The volume offset in bytes" },
	{ 'h', NULL, "Print the usage information" },
	{ 0, "source", "The source volume or MFT file" },
	{ 'v', NULL, NULL }
};

/* Tests the fsntfstools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = fsntfstools_getopt_get_options_string(
	          fsntfs_test_tools_getopt_options,
	          4,
	          options_string,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	FSNTFS_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "o:h" ),
	                  3 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = fsntfstools_getopt_get_options_string(
	          fsntfs_test_tools_getopt_options,
	          0,
	          options_string,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = fsntfstools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsntfstools_getopt_get_options_string(
	          fsntfs_test_tools_getopt_options,
	          4,
	          NULL,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsntfstools_getopt_get_options_string(
	          fsntfs_test_tools_getopt_options,
	          4,
	          options_string,
	          0 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsntfstools_getopt_get_options_string(
	          fsntfs_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fsntfstools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int compare_result  = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 */
	fsntfstools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	fsntfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	fsntfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsntfstools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_getopt.log" ),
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
	                  "The quick brown fox",
	                  19 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	/* Test wrapping text with indentation and long unbroken word
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsntfstools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	fsntfstools_getopt_wrapped_fprint(
	 file_stream,
	 10,
	 0,
	 "  ",
	 "supercalifragilisticexpialidocious\nsecond line",
	 46 );

	result = file_stream_close(
	          file_stream );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_getopt.log" ),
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

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

#if defined( HAVE_UNLINK )
	unlink(
	 "fsntfs_test_tools_getopt.log" );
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
	 "fsntfs_test_tools_getopt.log" );
#endif
	return( 0 );
}

/* Tests the fsntfstools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 */
	fsntfstools_getopt_usage_fprint(
	 NULL,
	 "fsntfstest",
	 "Test description",
	 fsntfs_test_tools_getopt_options,
	 4 );

	fsntfstools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 fsntfs_test_tools_getopt_options,
	 4 );

	fsntfstools_getopt_usage_fprint(
	 stdout,
	 "fsntfstest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing usage information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsntfstools_getopt_usage_fprint(
	 file_stream,
	 "fsntfstest",
	 "Test description",
	 fsntfs_test_tools_getopt_options,
	 4 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	FSNTFS_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 read_count );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "offset",
	                 read_count );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 read_count );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_UNLINK )
	unlink(
	 "fsntfs_test_tools_getopt.log" );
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
	 "fsntfs_test_tools_getopt.log" );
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
	 "fsntfstools_getopt_get_options_string",
	 fsntfs_test_tools_getopt_get_options_string );

	FSNTFS_TEST_RUN(
	 "fsntfstools_getopt_wrapped_fprint",
	 fsntfs_test_tools_getopt_wrapped_fprint );

	FSNTFS_TEST_RUN(
	 "fsntfstools_getopt_usage_fprint",
	 fsntfs_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
