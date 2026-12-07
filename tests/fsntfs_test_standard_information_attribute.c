/*
 * Library standard_information_attribute functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsntfs_test_libcerror.h"
#include "fsntfs_test_libfsntfs.h"
#include "fsntfs_test_macros.h"
#include "fsntfs_test_memory.h"
#include "fsntfs_test_unused.h"

#include "../libfsntfs/libfsntfs_attribute.h"
#include "../libfsntfs/libfsntfs_io_handle.h"
#include "../libfsntfs/libfsntfs_mft_attribute.h"
#include "../libfsntfs/libfsntfs_standard_information_attribute.h"

uint8_t fsntfs_test_standard_information_attribute_data1[ 96 ] = {
	0x10, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x48, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0xad, 0xca, 0xbc, 0x0c, 0xdc, 0x8e, 0xd0, 0x01,
	0xad, 0xca, 0xbc, 0x0c, 0xdc, 0x8e, 0xd0, 0x01, 0xad, 0xca, 0xbc, 0x0c, 0xdc, 0x8e, 0xd0, 0x01,
	0xad, 0xca, 0xbc, 0x0c, 0xdc, 0x8e, 0xd0, 0x01, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

uint8_t fsntfs_test_standard_information_attribute_data2[ 72 ] = {
	0x10, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x30, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0xad, 0xca, 0xbc, 0x0c, 0xdc, 0x8e, 0xd0, 0x01,
	0xad, 0xca, 0xbc, 0x0c, 0xdc, 0x8e, 0xd0, 0x01, 0xad, 0xca, 0xbc, 0x0c, 0xdc, 0x8e, 0xd0, 0x01,
	0xad, 0xca, 0xbc, 0x0c, 0xdc, 0x8e, 0xd0, 0x01, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

/* Tests a uint64_t getter function on a standard information attribute
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_standard_information_attribute_get_uint64(
     libfsntfs_attribute_t *attribute,
     libfsntfs_attribute_t *short_attribute,
     int (*get_function)(
          libfsntfs_attribute_t *,
          uint64_t *,
          libcerror_error_t ** ),
     uint64_t expected_value,
     int expected_short_result )
{
	libcerror_error_t *error                 = NULL;
	libfsntfs_mft_attribute_t *mft_attribute = NULL;
	intptr_t *value                          = NULL;
	uint64_t output_value                    = 0;
	uint32_t type                            = 0;
	int result                               = 0;

	/* Test regular cases
	 */
	result = get_function(
	          attribute,
	          &output_value,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_UINT64(
	 "output_value",
	 output_value,
	 expected_value );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with 48-byte standard information attribute
	 */
	result = get_function(
	          short_attribute,
	          &output_value,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 expected_short_result );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = get_function(
	          NULL,
	          &output_value,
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

	result = get_function(
	          attribute,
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

	type = ( (libfsntfs_internal_attribute_t *) attribute )->mft_attribute->type;

	( (libfsntfs_internal_attribute_t *) attribute )->mft_attribute->type = 0;

	result = get_function(
	          attribute,
	          &output_value,
	          &error );

	( (libfsntfs_internal_attribute_t *) attribute )->mft_attribute->type = type;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	mft_attribute = ( (libfsntfs_internal_attribute_t *) attribute )->mft_attribute;

	( (libfsntfs_internal_attribute_t *) attribute )->mft_attribute = NULL;

	result = get_function(
	          attribute,
	          &output_value,
	          &error );

	( (libfsntfs_internal_attribute_t *) attribute )->mft_attribute = mft_attribute;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	value = ( (libfsntfs_internal_attribute_t *) attribute )->value;

	( (libfsntfs_internal_attribute_t *) attribute )->value = NULL;

	result = get_function(
	          attribute,
	          &output_value,
	          &error );

	( (libfsntfs_internal_attribute_t *) attribute )->value = value;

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

/* Tests a uint32_t getter function on a standard information attribute
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_standard_information_attribute_get_uint32(
     libfsntfs_attribute_t *attribute,
     libfsntfs_attribute_t *short_attribute,
     int (*get_function)(
          libfsntfs_attribute_t *,
          uint32_t *,
          libcerror_error_t ** ),
     uint32_t expected_value,
     int expected_short_result )
{
	libcerror_error_t *error                 = NULL;
	libfsntfs_mft_attribute_t *mft_attribute = NULL;
	intptr_t *value                          = NULL;
	uint32_t output_value                    = 0;
	uint32_t type                            = 0;
	int result                               = 0;

	/* Test regular cases
	 */
	result = get_function(
	          attribute,
	          &output_value,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_UINT32(
	 "output_value",
	 output_value,
	 expected_value );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with 48-byte standard information attribute
	 */
	result = get_function(
	          short_attribute,
	          &output_value,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 expected_short_result );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = get_function(
	          NULL,
	          &output_value,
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

	result = get_function(
	          attribute,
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

	type = ( (libfsntfs_internal_attribute_t *) attribute )->mft_attribute->type;

	( (libfsntfs_internal_attribute_t *) attribute )->mft_attribute->type = 0;

	result = get_function(
	          attribute,
	          &output_value,
	          &error );

	( (libfsntfs_internal_attribute_t *) attribute )->mft_attribute->type = type;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	mft_attribute = ( (libfsntfs_internal_attribute_t *) attribute )->mft_attribute;

	( (libfsntfs_internal_attribute_t *) attribute )->mft_attribute = NULL;

	result = get_function(
	          attribute,
	          &output_value,
	          &error );

	( (libfsntfs_internal_attribute_t *) attribute )->mft_attribute = mft_attribute;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	value = ( (libfsntfs_internal_attribute_t *) attribute )->value;

	( (libfsntfs_internal_attribute_t *) attribute )->value = NULL;

	result = get_function(
	          attribute,
	          &output_value,
	          &error );

	( (libfsntfs_internal_attribute_t *) attribute )->value = value;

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

/* Tests the libfsntfs_standard_information_attribute_get_creation_time function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_standard_information_attribute_get_creation_time(
     libfsntfs_attribute_t *attribute,
     libfsntfs_attribute_t *short_attribute )
{
	return( fsntfs_test_standard_information_attribute_get_uint64(
	         attribute,
	         short_attribute,
	         &libfsntfs_standard_information_attribute_get_creation_time,
	         (uint64_t) 0x01d08edc0cbccaadULL,
	         1 ) );
}

/* Tests the libfsntfs_standard_information_attribute_get_modification_time function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_standard_information_attribute_get_modification_time(
     libfsntfs_attribute_t *attribute,
     libfsntfs_attribute_t *short_attribute )
{
	return( fsntfs_test_standard_information_attribute_get_uint64(
	         attribute,
	         short_attribute,
	         &libfsntfs_standard_information_attribute_get_modification_time,
	         (uint64_t) 0x01d08edc0cbccaadULL,
	         1 ) );
}

/* Tests the libfsntfs_standard_information_attribute_get_access_time function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_standard_information_attribute_get_access_time(
     libfsntfs_attribute_t *attribute,
     libfsntfs_attribute_t *short_attribute )
{
	return( fsntfs_test_standard_information_attribute_get_uint64(
	         attribute,
	         short_attribute,
	         &libfsntfs_standard_information_attribute_get_access_time,
	         (uint64_t) 0x01d08edc0cbccaadULL,
	         1 ) );
}

/* Tests the libfsntfs_standard_information_attribute_get_entry_modification_time function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_standard_information_attribute_get_entry_modification_time(
     libfsntfs_attribute_t *attribute,
     libfsntfs_attribute_t *short_attribute )
{
	return( fsntfs_test_standard_information_attribute_get_uint64(
	         attribute,
	         short_attribute,
	         &libfsntfs_standard_information_attribute_get_entry_modification_time,
	         (uint64_t) 0x01d08edc0cbccaadULL,
	         1 ) );
}

/* Tests the libfsntfs_standard_information_attribute_get_file_attribute_flags function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_standard_information_attribute_get_file_attribute_flags(
     libfsntfs_attribute_t *attribute,
     libfsntfs_attribute_t *short_attribute )
{
	return( fsntfs_test_standard_information_attribute_get_uint32(
	         attribute,
	         short_attribute,
	         &libfsntfs_standard_information_attribute_get_file_attribute_flags,
	         (uint32_t) 0x00000006UL,
	         1 ) );
}

/* Tests the libfsntfs_standard_information_attribute_get_owner_identifier function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_standard_information_attribute_get_owner_identifier(
     libfsntfs_attribute_t *attribute,
     libfsntfs_attribute_t *short_attribute )
{
	return( fsntfs_test_standard_information_attribute_get_uint32(
	         attribute,
	         short_attribute,
	         &libfsntfs_standard_information_attribute_get_owner_identifier,
	         (uint32_t) 1,
	         0 ) );
}

/* Tests the libfsntfs_standard_information_attribute_get_security_descriptor_identifier function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_standard_information_attribute_get_security_descriptor_identifier(
     libfsntfs_attribute_t *attribute,
     libfsntfs_attribute_t *short_attribute )
{
	return( fsntfs_test_standard_information_attribute_get_uint32(
	         attribute,
	         short_attribute,
	         &libfsntfs_standard_information_attribute_get_security_descriptor_identifier,
	         (uint32_t) 256,
	         0 ) );
}

/* Tests the libfsntfs_standard_information_attribute_get_update_sequence_number function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_standard_information_attribute_get_update_sequence_number(
     libfsntfs_attribute_t *attribute,
     libfsntfs_attribute_t *short_attribute )
{
	return( fsntfs_test_standard_information_attribute_get_uint64(
	         attribute,
	         short_attribute,
	         &libfsntfs_standard_information_attribute_get_update_sequence_number,
	         (uint64_t) 0x42,
	         0 ) );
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
	libcerror_error_t *error                       = NULL;
	libfsntfs_attribute_t *attribute               = NULL;
	libfsntfs_attribute_t *short_attribute         = NULL;
	libfsntfs_io_handle_t *io_handle               = NULL;
	libfsntfs_mft_attribute_t *mft_attribute       = NULL;
	libfsntfs_mft_attribute_t *short_mft_attribute = NULL;
	int result                                     = 0;
#endif

	FSNTFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSNTFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize attributes for tests
	 */
	result = libfsntfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->cluster_block_size = 4096;

	result = libfsntfs_mft_attribute_initialize(
	          &mft_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "mft_attribute",
	 mft_attribute );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_mft_attribute_read_data(
	          mft_attribute,
	          io_handle,
	          fsntfs_test_standard_information_attribute_data1,
	          96,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_attribute_initialize(
	          &attribute,
	          mft_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute",
	 attribute );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_internal_attribute_read_value(
	          (libfsntfs_internal_attribute_t *) attribute,
	          io_handle,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_mft_attribute_initialize(
	          &short_mft_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "short_mft_attribute",
	 short_mft_attribute );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_mft_attribute_read_data(
	          short_mft_attribute,
	          io_handle,
	          fsntfs_test_standard_information_attribute_data2,
	          72,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_attribute_initialize(
	          &short_attribute,
	          short_mft_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "short_attribute",
	 short_attribute );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_internal_attribute_read_value(
	          (libfsntfs_internal_attribute_t *) short_attribute,
	          io_handle,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSNTFS_TEST_RUN_WITH_ARGS(
	 "libfsntfs_standard_information_attribute_get_creation_time",
	 fsntfs_test_standard_information_attribute_get_creation_time,
	 attribute,
	 short_attribute );

	FSNTFS_TEST_RUN_WITH_ARGS(
	 "libfsntfs_standard_information_attribute_get_modification_time",
	 fsntfs_test_standard_information_attribute_get_modification_time,
	 attribute,
	 short_attribute );

	FSNTFS_TEST_RUN_WITH_ARGS(
	 "libfsntfs_standard_information_attribute_get_access_time",
	 fsntfs_test_standard_information_attribute_get_access_time,
	 attribute,
	 short_attribute );

	FSNTFS_TEST_RUN_WITH_ARGS(
	 "libfsntfs_standard_information_attribute_get_entry_modification_time",
	 fsntfs_test_standard_information_attribute_get_entry_modification_time,
	 attribute,
	 short_attribute );

	FSNTFS_TEST_RUN_WITH_ARGS(
	 "libfsntfs_standard_information_attribute_get_file_attribute_flags",
	 fsntfs_test_standard_information_attribute_get_file_attribute_flags,
	 attribute,
	 short_attribute );

	FSNTFS_TEST_RUN_WITH_ARGS(
	 "libfsntfs_standard_information_attribute_get_owner_identifier",
	 fsntfs_test_standard_information_attribute_get_owner_identifier,
	 attribute,
	 short_attribute );

	FSNTFS_TEST_RUN_WITH_ARGS(
	 "libfsntfs_standard_information_attribute_get_security_descriptor_identifier",
	 fsntfs_test_standard_information_attribute_get_security_descriptor_identifier,
	 attribute,
	 short_attribute );

	FSNTFS_TEST_RUN_WITH_ARGS(
	 "libfsntfs_standard_information_attribute_get_update_sequence_number",
	 fsntfs_test_standard_information_attribute_get_update_sequence_number,
	 attribute,
	 short_attribute );

	/* Clean up
	 */
	result = libfsntfs_internal_attribute_free(
	          (libfsntfs_internal_attribute_t **) &short_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "short_attribute",
	 short_attribute );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_mft_attribute_free(
	          &short_mft_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "short_mft_attribute",
	 short_mft_attribute );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_internal_attribute_free(
	          (libfsntfs_internal_attribute_t **) &attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "attribute",
	 attribute );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_mft_attribute_free(
	          &mft_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "mft_attribute",
	 mft_attribute );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_io_handle_free(
	          &io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( short_attribute != NULL )
	{
		libfsntfs_internal_attribute_free(
		 (libfsntfs_internal_attribute_t **) &short_attribute,
		 NULL );
	}
	if( short_mft_attribute != NULL )
	{
		libfsntfs_mft_attribute_free(
		 &short_mft_attribute,
		 NULL );
	}
	if( attribute != NULL )
	{
		libfsntfs_internal_attribute_free(
		 (libfsntfs_internal_attribute_t **) &attribute,
		 NULL );
	}
	if( mft_attribute != NULL )
	{
		libfsntfs_mft_attribute_free(
		 &mft_attribute,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsntfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT ) */
}
