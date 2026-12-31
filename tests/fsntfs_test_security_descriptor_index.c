/*
 * Library security_descriptor_index type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsntfs_test_libbfio.h"
#include "fsntfs_test_libcerror.h"
#include "fsntfs_test_libfsntfs.h"
#include "fsntfs_test_macros.h"
#include "fsntfs_test_memory.h"
#include "fsntfs_test_unused.h"

#include "../libfsntfs/libfsntfs_definitions.h"
#include "../libfsntfs/libfsntfs_io_handle.h"
#include "../libfsntfs/libfsntfs_mft_attribute.h"
#include "../libfsntfs/libfsntfs_mft_entry.h"
#include "../libfsntfs/libfsntfs_security_descriptor_index.h"
#include "../libfsntfs/libfsntfs_security_descriptor_values.h"

uint8_t fsntfs_test_security_descriptor_index_data1[ 80 ] = {
	0x80, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x01, 0x04, 0x40, 0x00, 0x00, 0x00, 0x08, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x48, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xfc, 0x02, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0x02, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x24, 0x00, 0x53, 0x00, 0x44, 0x00, 0x53, 0x00, 0x21, 0x41, 0xd2, 0x50, 0x00, 0xf8, 0xff, 0xff };

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

/* Tests the libfsntfs_security_descriptor_index_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_security_descriptor_index_initialize(
     void )
{
	libbfio_handle_t *file_io_handle                                 = NULL;
	libcerror_error_t *error                                         = NULL;
	libfsntfs_io_handle_t *io_handle                                 = NULL;
	libfsntfs_mft_attribute_t *data_attribute                        = NULL;
	libfsntfs_security_descriptor_index_t *security_descriptor_index = NULL;
	int result                                                       = 0;

#if defined( HAVE_FSNTFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                                  = 1;
	int number_of_memset_fail_tests                                  = 1;
	int test_number                                                  = 0;
#endif

	/* Initialize test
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
	          &data_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "data_attribute",
	 data_attribute );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_mft_attribute_read_data(
	          data_attribute,
	          io_handle,
	          fsntfs_test_security_descriptor_index_data1,
	          80,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsntfs_security_descriptor_index_initialize(
	          &security_descriptor_index,
	          io_handle,
	          file_io_handle,
	          data_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "security_descriptor_index",
	 security_descriptor_index );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_security_descriptor_index_free(
	          &security_descriptor_index,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "security_descriptor_index",
	 security_descriptor_index );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_security_descriptor_index_initialize(
	          NULL,
	          io_handle,
	          file_io_handle,
	          data_attribute,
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

	security_descriptor_index = (libfsntfs_security_descriptor_index_t *) 0x12345678UL;

	result = libfsntfs_security_descriptor_index_initialize(
	          &security_descriptor_index,
	          io_handle,
	          file_io_handle,
	          data_attribute,
	          &error );

	security_descriptor_index = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_security_descriptor_index_initialize(
	          &security_descriptor_index,
	          io_handle,
	          file_io_handle,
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

#if defined( HAVE_FSNTFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsntfs_security_descriptor_index_initialize with malloc failing
		 */
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = libfsntfs_security_descriptor_index_initialize(
		          &security_descriptor_index,
		          io_handle,
		          file_io_handle,
		          data_attribute,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( security_descriptor_index != NULL )
			{
				libfsntfs_security_descriptor_index_free(
				 &security_descriptor_index,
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
			 "security_descriptor_index",
			 security_descriptor_index );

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
		/* Test libfsntfs_security_descriptor_index_initialize with memset failing
		 */
		fsntfs_test_memset_attempts_before_fail = test_number;

		result = libfsntfs_security_descriptor_index_initialize(
		          &security_descriptor_index,
		          io_handle,
		          file_io_handle,
		          data_attribute,
		          &error );

		if( fsntfs_test_memset_attempts_before_fail != -1 )
		{
			fsntfs_test_memset_attempts_before_fail = -1;

			if( security_descriptor_index != NULL )
			{
				libfsntfs_security_descriptor_index_free(
				 &security_descriptor_index,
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
			 "security_descriptor_index",
			 security_descriptor_index );

			FSNTFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSNTFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsntfs_mft_attribute_free(
	          &data_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "data_attribute",
	 data_attribute );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( security_descriptor_index != NULL )
	{
		libfsntfs_security_descriptor_index_free(
		 &security_descriptor_index,
		 NULL );
	}
	if( data_attribute != NULL )
	{
		libfsntfs_mft_attribute_free(
		 &data_attribute,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsntfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsntfs_security_descriptor_index_free function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_security_descriptor_index_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsntfs_security_descriptor_index_free(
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

/* Helper to write a $SII index value entry into a buffer
 * Returns the number of bytes written
 */
size_t fsntfs_test_security_descriptor_index_write_sii_value(
        uint8_t *buffer,
        uint32_t hash,
        uint32_t identifier,
        uint64_t data_offset,
        uint32_t data_size,
        uint32_t flags,
        uint64_t sub_node_vcn )
{
	uint16_t entry_size = 0;

	if( ( flags & LIBFSNTFS_INDEX_VALUE_FLAG_IS_LAST ) != 0 )
	{
		entry_size = ( ( flags & LIBFSNTFS_INDEX_VALUE_FLAG_IS_BRANCH_NODE ) != 0 ) ? 24 : 16;

		if( memory_set(
		     buffer,
		     0,
		     entry_size ) == NULL )
		{
			return( 0 );
		}

		byte_stream_copy_from_uint16_little_endian(
		 &( buffer[ 8 ] ),
		 entry_size );

		byte_stream_copy_from_uint32_little_endian(
		 &( buffer[ 12 ] ),
		 flags );

		if( ( flags & LIBFSNTFS_INDEX_VALUE_FLAG_IS_BRANCH_NODE ) != 0 )
		{
			byte_stream_copy_from_uint64_little_endian(
			 &( buffer[ 16 ] ),
			 sub_node_vcn );
		}
		return( (size_t) entry_size );
	}
	entry_size = ( ( flags & LIBFSNTFS_INDEX_VALUE_FLAG_IS_BRANCH_NODE ) != 0 ) ? 48 : 40;

	if( memory_set(
	     buffer,
	     0,
	     entry_size ) == NULL )
	{
		return( 0 );
	}

	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 8 ] ),
	 entry_size );

	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 10 ] ),
	 4 );

	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 12 ] ),
	 flags );

	/* Key data: identifier (4 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 16 ] ),
	 identifier );

	/* Value data: fsntfs_secure_index_value_t (20 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 20 ] ),
	 hash );

	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 24 ] ),
	 identifier );

	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 28 ] ),
	 data_offset );

	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 36 ] ),
	 data_size );

	if( ( flags & LIBFSNTFS_INDEX_VALUE_FLAG_IS_BRANCH_NODE ) != 0 )
	{
		byte_stream_copy_from_uint64_little_endian(
		 &( buffer[ 40 ] ),
		 sub_node_vcn );
	}
	return( (size_t) entry_size );
}

/* Helper to build a synthetic $Secure MFT entry and backing disk image
 * Cluster 0 (offset 0x0000): $SDS stream (id 256 valid, id 257 valid, id 258 invalid SD)
 * Cluster 1 (offset 0x1000): $SII index allocation VCN 0 (empty)
 * Cluster 2 (offset 0x2000): $SII index allocation VCN 1 (contains id 257)
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_security_descriptor_index_build_test_data(
     uint8_t *disk_data,
     uint8_t *mft_entry_data,
     uint8_t *sds_attribute_data,
     uint32_t root_attribute_type,
     uint32_t root_collation_type )
{
	uint8_t valid_sd[ 100 ] = {
		0x01, 0x00, 0x04, 0x80, 0x48, 0x00, 0x00, 0x00, 0x54, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x14, 0x00, 0x00, 0x00, 0x02, 0x00, 0x34, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x00,
		0x89, 0x00, 0x12, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x12, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x18, 0x00, 0x89, 0x00, 0x12, 0x00, 0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05,
		0x20, 0x00, 0x00, 0x00, 0x20, 0x02, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05,
		0x12, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x20, 0x00, 0x00, 0x00,
		0x20, 0x02, 0x00, 0x00 };

	size_t attr_offset  = 0;
	size_t node_offset  = 0;
	size_t sub_offset   = 0;
	size_t value_offset = 0;
	int sector_index    = 0;

	if( memory_set(
	     disk_data,
	     0,
	     16384 ) == NULL )
	{
		return( 0 );
	}
	if( memory_set(
	     mft_entry_data,
	     0,
	     1024 ) == NULL )
	{
		return( 0 );
	}
	if( memory_set(
	     sds_attribute_data,
	     0,
	     80 ) == NULL )
	{
		return( 0 );
	}

	/* Build $SDS stream in cluster 0 (offset 0x0000)
	 * Entry for id 256 at offset 0x0000 (valid 100-byte SD, total 120 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ 0x0000 ] ),
	 0x11223344UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ 0x0004 ] ),
	 256 );
	byte_stream_copy_from_uint64_little_endian(
	 &( disk_data[ 0x0008 ] ),
	 (uint64_t) 0x0000 );
	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ 0x0010 ] ),
	 120 );
	if( memory_copy(
	     &( disk_data[ 0x0014 ] ),
	     valid_sd,
	     100 ) == NULL )
	{
		return( 0 );
	}

	/* Entry for id 257 at offset 0x0100 (valid 100-byte SD, total 120 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ 0x0100 ] ),
	 0x22334455UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ 0x0104 ] ),
	 257 );
	byte_stream_copy_from_uint64_little_endian(
	 &( disk_data[ 0x0108 ] ),
	 (uint64_t) 0x0100 );
	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ 0x0110 ] ),
	 120 );
	if( memory_copy(
	     &( disk_data[ 0x0114 ] ),
	     valid_sd,
	     100 ) == NULL )
	{
		return( 0 );
	}

	/* Entry for id 258 at offset 4060 (20-byte header fits, 100-byte SD truncated -> triggers read failure after sds_index_value)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ 4060 ] ),
	 0x33445566UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ 4064 ] ),
	 258 );
	byte_stream_copy_from_uint64_little_endian(
	 &( disk_data[ 4068 ] ),
	 (uint64_t) 4060 );
	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ 4076 ] ),
	 120 );

	/* Build $SII INDX sub-node at cluster 2 (VCN 1 -> offset 0x2000)
	 */
	sub_offset = 0x2000;
	if( memory_copy(
	     &( disk_data[ sub_offset ] ),
	     "INDX",
	     4 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( disk_data[ sub_offset + 4 ] ),
	 40 );
	byte_stream_copy_from_uint16_little_endian(
	 &( disk_data[ sub_offset + 6 ] ),
	 9 );
	byte_stream_copy_from_uint64_little_endian(
	 &( disk_data[ sub_offset + 16 ] ),
	 (uint64_t) 1 );

	/* Fixup value = 0x0001 at offset 40, and at end of each 512-byte sector
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( disk_data[ sub_offset + 40 ] ),
	 0x0001 );

	for( sector_index = 0;
	     sector_index < 8;
	     sector_index++ )
	{
		byte_stream_copy_from_uint16_little_endian(
		 &( disk_data[ sub_offset + ( ( sector_index + 1 ) * 512 ) - 2 ] ),
		 0x0001 );
	}
	/* Index node header starts at sub_offset + 24; values start at +40 (offset 64 in INDX)
	 */
	node_offset  = sub_offset + 24;
	value_offset = sub_offset + 64;

	value_offset += fsntfs_test_security_descriptor_index_write_sii_value(
	                 &( disk_data[ value_offset ] ),
	                 0x22334455UL,
	                 257,
	                 0x0100,
	                 120,
	                 0,
	                 0 );

	value_offset += fsntfs_test_security_descriptor_index_write_sii_value(
	                 &( disk_data[ value_offset ] ),
	                 0,
	                 0,
	                 0,
	                 0,
	                 LIBFSNTFS_INDEX_VALUE_FLAG_IS_LAST,
	                 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ node_offset + 0 ] ),
	 40 );
	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ node_offset + 4 ] ),
	 (uint32_t) ( value_offset - node_offset ) );
	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ node_offset + 8 ] ),
	 4096 - 24 );
	byte_stream_copy_from_uint32_little_endian(
	 &( disk_data[ node_offset + 12 ] ),
	 0 );

	/* Build non-resident $SDS $DATA attribute pointing to cluster 0 (1 cluster = 4096 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( sds_attribute_data[ 0 ] ),
	 LIBFSNTFS_ATTRIBUTE_TYPE_DATA );
	byte_stream_copy_from_uint32_little_endian(
	 &( sds_attribute_data[ 4 ] ),
	 80 );
	sds_attribute_data[ 8 ] = 1;
	sds_attribute_data[ 9 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( sds_attribute_data[ 10 ] ),
	 64 );
	byte_stream_copy_from_uint16_little_endian(
	 &( sds_attribute_data[ 14 ] ),
	 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( sds_attribute_data[ 16 ] ),
	 (uint64_t) 0 );
	byte_stream_copy_from_uint64_little_endian(
	 &( sds_attribute_data[ 24 ] ),
	 (uint64_t) 0 );
	byte_stream_copy_from_uint16_little_endian(
	 &( sds_attribute_data[ 32 ] ),
	 72 );
	byte_stream_copy_from_uint64_little_endian(
	 &( sds_attribute_data[ 40 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( sds_attribute_data[ 48 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( sds_attribute_data[ 56 ] ),
	 (uint64_t) 4096 );
	/* UTF-16LE "$SDS"
	 */
	sds_attribute_data[ 64 ] = '$';
	sds_attribute_data[ 66 ] = 'S';
	sds_attribute_data[ 68 ] = 'D';
	sds_attribute_data[ 70 ] = 'S';
	/* Data run: 1 cluster at LCN 0 (header 0x11, size 1, offset 0)
	 */
	sds_attribute_data[ 72 ] = 0x11;
	sds_attribute_data[ 73 ] = 0x01;
	sds_attribute_data[ 74 ] = 0x00;
	sds_attribute_data[ 75 ] = 0x00;

	/* Build MFT entry header (1024 bytes, fixup at 48, 3 fixup values, attributes at 56)
	 */
	if( memory_copy(
	     mft_entry_data,
	     "FILE",
	     4 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 4 ] ),
	 48 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 6 ] ),
	 3 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 16 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 18 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 20 ] ),
	 56 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 22 ] ),
	 0x0001 );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ 28 ] ),
	 1024 );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ 44 ] ),
	 9 );

	/* Attribute 1: resident $INDEX_ROOT named "$SII"
	 * Contains: id 256 (leaf), id 258 (branch -> VCN 1), id 259 (bad data_size), IS_LAST
	 */
	attr_offset  = 56;
	node_offset  = attr_offset + 32 + 16;
	value_offset = node_offset + 16;

	value_offset += fsntfs_test_security_descriptor_index_write_sii_value(
	                 &( mft_entry_data[ value_offset ] ),
	                 0x11223344UL,
	                 256,
	                 0x0000,
	                 120,
	                 0,
	                 0 );

	value_offset += fsntfs_test_security_descriptor_index_write_sii_value(
	                 &( mft_entry_data[ value_offset ] ),
	                 0x33445566UL,
	                 258,
	                 4060,
	                 120,
	                 LIBFSNTFS_INDEX_VALUE_FLAG_IS_BRANCH_NODE,
	                 1 );

	value_offset += fsntfs_test_security_descriptor_index_write_sii_value(
	                 &( mft_entry_data[ value_offset ] ),
	                 0x44556677UL,
	                 259,
	                 0x0300,
	                 10,
	                 0,
	                 0 );

	value_offset += fsntfs_test_security_descriptor_index_write_sii_value(
	                 &( mft_entry_data[ value_offset ] ),
	                 0x55667788UL,
	                 260,
	                 0x8000000000000000ULL,
	                 120,
	                 0,
	                 0 );

	value_offset += fsntfs_test_security_descriptor_index_write_sii_value(
	                 &( mft_entry_data[ value_offset ] ),
	                 0,
	                 0,
	                 0,
	                 0,
	                 LIBFSNTFS_INDEX_VALUE_FLAG_IS_LAST,
	                 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 0 ] ),
	 LIBFSNTFS_ATTRIBUTE_TYPE_INDEX_ROOT );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 4 ] ),
	 (uint32_t) ( value_offset - attr_offset ) );
	mft_entry_data[ attr_offset + 8 ] = 0;
	mft_entry_data[ attr_offset + 9 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ attr_offset + 10 ] ),
	 24 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ attr_offset + 14 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 16 ] ),
	 (uint32_t) ( value_offset - ( attr_offset + 32 ) ) );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ attr_offset + 20 ] ),
	 32 );
	mft_entry_data[ attr_offset + 24 ] = '$';
	mft_entry_data[ attr_offset + 26 ] = 'S';
	mft_entry_data[ attr_offset + 28 ] = 'I';
	mft_entry_data[ attr_offset + 30 ] = 'I';

	/* Index root header at attr_offset + 32
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 32 ] ),
	 root_attribute_type );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 36 ] ),
	 root_collation_type );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 40 ] ),
	 4096 );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 44 ] ),
	 1 );

	/* Index node header at node_offset
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ node_offset + 0 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ node_offset + 4 ] ),
	 (uint32_t) ( value_offset - node_offset ) );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ node_offset + 8 ] ),
	 (uint32_t) ( value_offset - node_offset ) );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ node_offset + 12 ] ),
	 LIBFSNTFS_INDEX_NODE_FLAG_HAS_ALLOCATION_ATTRIBUTE );

	attr_offset = value_offset;

	/* Attribute 2: non-resident $INDEX_ALLOCATION named "$SII" (2 clusters at LCN 1 -> VCN 0, 1)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 0 ] ),
	 LIBFSNTFS_ATTRIBUTE_TYPE_INDEX_ALLOCATION );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 4 ] ),
	 80 );
	mft_entry_data[ attr_offset + 8 ] = 1;
	mft_entry_data[ attr_offset + 9 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ attr_offset + 10 ] ),
	 64 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ attr_offset + 14 ] ),
	 3 );
	byte_stream_copy_from_uint64_little_endian(
	 &( mft_entry_data[ attr_offset + 16 ] ),
	 (uint64_t) 0 );
	byte_stream_copy_from_uint64_little_endian(
	 &( mft_entry_data[ attr_offset + 24 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ attr_offset + 32 ] ),
	 72 );
	byte_stream_copy_from_uint64_little_endian(
	 &( mft_entry_data[ attr_offset + 40 ] ),
	 (uint64_t) 8192 );
	byte_stream_copy_from_uint64_little_endian(
	 &( mft_entry_data[ attr_offset + 48 ] ),
	 (uint64_t) 8192 );
	byte_stream_copy_from_uint64_little_endian(
	 &( mft_entry_data[ attr_offset + 56 ] ),
	 (uint64_t) 8192 );
	mft_entry_data[ attr_offset + 64 ] = '$';
	mft_entry_data[ attr_offset + 66 ] = 'S';
	mft_entry_data[ attr_offset + 68 ] = 'I';
	mft_entry_data[ attr_offset + 70 ] = 'I';
	mft_entry_data[ attr_offset + 72 ] = 0x11;
	mft_entry_data[ attr_offset + 73 ] = 0x02;
	mft_entry_data[ attr_offset + 74 ] = 0x01;
	mft_entry_data[ attr_offset + 75 ] = 0x00;

	attr_offset += 80;

	/* Attribute 3: resident $BITMAP named "$SII" (bits 0 and 1 allocated: 0x03)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 0 ] ),
	 LIBFSNTFS_ATTRIBUTE_TYPE_BITMAP );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 4 ] ),
	 40 );
	mft_entry_data[ attr_offset + 8 ] = 0;
	mft_entry_data[ attr_offset + 9 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ attr_offset + 10 ] ),
	 24 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ attr_offset + 14 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 16 ] ),
	 8 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ attr_offset + 20 ] ),
	 32 );
	mft_entry_data[ attr_offset + 24 ] = '$';
	mft_entry_data[ attr_offset + 26 ] = 'S';
	mft_entry_data[ attr_offset + 28 ] = 'I';
	mft_entry_data[ attr_offset + 30 ] = 'I';
	mft_entry_data[ attr_offset + 32 ] = 0x03;

	attr_offset += 40;

	/* End of attributes marker
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset ] ),
	 LIBFSNTFS_ATTRIBUTE_TYPE_END_OF_ATTRIBUTES );
	attr_offset += 8;

	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ 24 ] ),
	 (uint32_t) attr_offset );

	/* Apply fixup values to MFT entry (placeholder 0x0002 at offset 48, 510, 1022)
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 48 ] ),
	 0x0002 );
	mft_entry_data[ 50 ] = mft_entry_data[ 510 ];
	mft_entry_data[ 51 ] = mft_entry_data[ 511 ];
	mft_entry_data[ 52 ] = mft_entry_data[ 1022 ];
	mft_entry_data[ 53 ] = mft_entry_data[ 1023 ];
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 510 ] ),
	 0x0002 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 1022 ] ),
	 0x0002 );

	return( 1 );
}

/* Tests the libfsntfs_security_descriptor_index_read_sii_index and
 * libfsntfs_security_descriptor_index_get_entry_by_identifier functions
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_security_descriptor_index_read_and_get_entry(
     void )
{
	uint8_t disk_data[ 16384 ];
	uint8_t mft_entry_data[ 1024 ];
	uint8_t sds_attribute_data[ 80 ];

	libbfio_handle_t *file_io_handle                                    = NULL;
	libcerror_error_t *error                                            = NULL;
	libfsntfs_io_handle_t *io_handle                                    = NULL;
	libfsntfs_mft_attribute_t *data_attribute                           = NULL;
	libfsntfs_mft_entry_t *mft_entry                                    = NULL;
	libfsntfs_security_descriptor_index_t *security_descriptor_index    = NULL;
	libfsntfs_security_descriptor_values_t *security_descriptor_values  = NULL;
	size_t data_size                                                    = 0;
	int result                                                          = 0;

	/* Initialize test data
	 */
	fsntfs_test_security_descriptor_index_build_test_data(
	 disk_data,
	 mft_entry_data,
	 sds_attribute_data,
	 0,
	 16 );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          disk_data,
	          16384,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	io_handle->bytes_per_sector   = 512;
	io_handle->cluster_block_size = 4096;
	io_handle->mft_entry_size     = 1024;
	io_handle->index_entry_size   = 4096;

	result = libfsntfs_mft_attribute_initialize(
	          &data_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_mft_attribute_read_data(
	          data_attribute,
	          io_handle,
	          sds_attribute_data,
	          80,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_mft_entry_initialize(
	          &mft_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_mft_entry_read_data(
	          mft_entry,
	          mft_entry_data,
	          1024,
	          9,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_entry_read_attributes_data(
	          mft_entry,
	          io_handle,
	          mft_entry_data,
	          1024,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_security_descriptor_index_initialize(
	          &security_descriptor_index,
	          io_handle,
	          file_io_handle,
	          data_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_entry_by_identifier before read_sii_index (missing sii_index)
	 */
	result = libfsntfs_security_descriptor_index_get_entry_by_identifier(
	          security_descriptor_index,
	          file_io_handle,
	          256,
	          &security_descriptor_values,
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

	/* Test read_sii_index error case: NULL index
	 */
	result = libfsntfs_security_descriptor_index_read_sii_index(
	          NULL,
	          io_handle,
	          file_io_handle,
	          mft_entry,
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

	/* Test read_sii_index regular case
	 */
	result = libfsntfs_security_descriptor_index_read_sii_index(
	          security_descriptor_index,
	          io_handle,
	          file_io_handle,
	          mft_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test read_sii_index when already set
	 */
	result = libfsntfs_security_descriptor_index_read_sii_index(
	          security_descriptor_index,
	          io_handle,
	          file_io_handle,
	          mft_entry,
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

	/* Test lookup in root node (identifier 256)
	 */
	result = libfsntfs_security_descriptor_index_get_entry_by_identifier(
	          security_descriptor_index,
	          file_io_handle,
	          256,
	          &security_descriptor_values,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "security_descriptor_values",
	 security_descriptor_values );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_security_descriptor_values_get_data_size(
	          security_descriptor_values,
	          &data_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 100 );

	result = libfsntfs_security_descriptor_values_free(
	          &security_descriptor_values,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test lookup in branch sub-node VCN 1 (identifier 257 < 258)
	 */
	result = libfsntfs_security_descriptor_index_get_entry_by_identifier(
	          security_descriptor_index,
	          file_io_handle,
	          257,
	          &security_descriptor_values,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "security_descriptor_values",
	 security_descriptor_values );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_security_descriptor_values_free(
	          &security_descriptor_values,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test lookup for non-existent identifier (returns 0)
	 */
	result = libfsntfs_security_descriptor_index_get_entry_by_identifier(
	          security_descriptor_index,
	          file_io_handle,
	          999,
	          &security_descriptor_values,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "security_descriptor_values",
	 security_descriptor_values );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test lookup for identifier 258 with corrupt SD (must fail cleanly without leaking sds_index_value)
	 */
	result = libfsntfs_security_descriptor_index_get_entry_by_identifier(
	          security_descriptor_index,
	          file_io_handle,
	          258,
	          &security_descriptor_values,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "security_descriptor_values",
	 security_descriptor_values );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test lookup for identifier 259 with unsupported data_size < 40
	 */
	result = libfsntfs_security_descriptor_index_get_entry_by_identifier(
	          security_descriptor_index,
	          file_io_handle,
	          259,
	          &security_descriptor_values,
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

	/* Test lookup for identifier 260 with data_offset > INT64_MAX
	 */
	result = libfsntfs_security_descriptor_index_get_entry_by_identifier(
	          security_descriptor_index,
	          file_io_handle,
	          260,
	          &security_descriptor_values,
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

	/* Test error cases for get_entry_by_identifier and get_entry_from_index_node_by_identifier
	 */
	result = libfsntfs_security_descriptor_index_get_entry_by_identifier(
	          NULL,
	          file_io_handle,
	          256,
	          &security_descriptor_values,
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

	result = libfsntfs_security_descriptor_index_get_entry_from_index_node_by_identifier(
	          NULL,
	          file_io_handle,
	          security_descriptor_index->sii_index->root_node,
	          256,
	          &security_descriptor_values,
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

	result = libfsntfs_security_descriptor_index_get_entry_from_index_node_by_identifier(
	          security_descriptor_index,
	          file_io_handle,
	          security_descriptor_index->sii_index->root_node,
	          256,
	          NULL,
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

	result = libfsntfs_security_descriptor_index_get_entry_from_index_node_by_identifier(
	          security_descriptor_index,
	          file_io_handle,
	          security_descriptor_index->sii_index->root_node,
	          256,
	          &security_descriptor_values,
	          -1,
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

	result = libfsntfs_security_descriptor_index_get_entry_from_index_node_by_identifier(
	          security_descriptor_index,
	          file_io_handle,
	          security_descriptor_index->sii_index->root_node,
	          256,
	          &security_descriptor_values,
	          LIBFSNTFS_MAXIMUM_RECURSION_DEPTH + 1,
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
	result = libfsntfs_security_descriptor_index_free(
	          &security_descriptor_index,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_entry_free(
	          &mft_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test unsupported attribute_type != 0 and collation_type != 16
	 */
	fsntfs_test_security_descriptor_index_build_test_data(
	 disk_data,
	 mft_entry_data,
	 sds_attribute_data,
	 0x30,
	 16 );

	result = libfsntfs_mft_entry_initialize(
	          &mft_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_entry_read_data(
	          mft_entry,
	          mft_entry_data,
	          1024,
	          9,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_entry_read_attributes_data(
	          mft_entry,
	          io_handle,
	          mft_entry_data,
	          1024,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_security_descriptor_index_initialize(
	          &security_descriptor_index,
	          io_handle,
	          file_io_handle,
	          data_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_security_descriptor_index_read_sii_index(
	          security_descriptor_index,
	          io_handle,
	          file_io_handle,
	          mft_entry,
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

	result = libfsntfs_mft_entry_free(
	          &mft_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsntfs_test_security_descriptor_index_build_test_data(
	 disk_data,
	 mft_entry_data,
	 sds_attribute_data,
	 0,
	 1 );

	result = libfsntfs_mft_entry_initialize(
	          &mft_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_entry_read_data(
	          mft_entry,
	          mft_entry_data,
	          1024,
	          9,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_entry_read_attributes_data(
	          mft_entry,
	          io_handle,
	          mft_entry_data,
	          1024,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_security_descriptor_index_read_sii_index(
	          security_descriptor_index,
	          io_handle,
	          file_io_handle,
	          mft_entry,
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

	result = libfsntfs_security_descriptor_index_free(
	          &security_descriptor_index,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_entry_free(
	          &mft_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_attribute_free(
	          &data_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_io_handle_free(
	          &io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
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
	if( security_descriptor_values != NULL )
	{
		libfsntfs_security_descriptor_values_free(
		 &security_descriptor_values,
		 NULL );
	}
	if( security_descriptor_index != NULL )
	{
		libfsntfs_security_descriptor_index_free(
		 &security_descriptor_index,
		 NULL );
	}
	if( mft_entry != NULL )
	{
		libfsntfs_mft_entry_free(
		 &mft_entry,
		 NULL );
	}
	if( data_attribute != NULL )
	{
		libfsntfs_mft_attribute_free(
		 &data_attribute,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsntfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests reading from a large multi-segment $SDS stream at offsets where
 * number_of_segments * offset would overflow signed off64_t
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_security_descriptor_index_large_sds_offset(
     void )
{
	uint8_t disk_data[ 16384 ];
	uint8_t mft_entry_data[ 1024 ];
	uint8_t sds_attribute_data[ 80 ];

	libbfio_handle_t *file_io_handle                                   = NULL;
	libcerror_error_t *error                                           = NULL;
	libfsntfs_io_handle_t *io_handle                                   = NULL;
	libfsntfs_mft_attribute_t *data_attribute                          = NULL;
	libfsntfs_mft_entry_t *mft_entry                                   = NULL;
	libfsntfs_security_descriptor_index_t *security_descriptor_index   = NULL;
	libfsntfs_security_descriptor_values_t *security_descriptor_values = NULL;
	void *memset_result                                                = NULL;
	size_t attr_offset                                                 = 0;
	size_t node_offset                                                 = 0;
	size_t value_offset                                                = 0;
	int result                                                         = 0;

	/* Build a 2-segment $SDS stream (4096-byte run + sparse tail up to 0x5000000000000000)
	 */
	fsntfs_test_security_descriptor_index_build_test_data(
	 disk_data,
	 mft_entry_data,
	 sds_attribute_data,
	 0,
	 16 );

	byte_stream_copy_from_uint64_little_endian(
	 &( sds_attribute_data[ 48 ] ),
	 (uint64_t) 0x5000000000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( sds_attribute_data[ 56 ] ),
	 (uint64_t) 4096 );

	/* Rebuild MFT entry with SII entries at large offsets
	 */
	memset_result = memory_set(
	                 mft_entry_data,
	                 0,
	                 1024 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_copy(
	                 mft_entry_data,
	                 "FILE",
	                 4 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 4 ] ),
	 48 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 6 ] ),
	 3 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 16 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 18 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 20 ] ),
	 56 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 22 ] ),
	 0x0001 );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ 28 ] ),
	 1024 );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ 44 ] ),
	 9 );

	attr_offset  = 56;
	node_offset  = attr_offset + 32 + 16;
	value_offset = node_offset + 16;

	/* id 300: offset = 4918494846933117440 (2 * offset > INT64_MAX)
	 */
	value_offset += fsntfs_test_security_descriptor_index_write_sii_value(
	                 &( mft_entry_data[ value_offset ] ),
	                 0x11223344UL,
	                 300,
	                 (uint64_t) 4918494846933117440ULL,
	                 120,
	                 0,
	                 0 );

	/* id 301: offset + data_size > INT64_MAX
	 */
	value_offset += fsntfs_test_security_descriptor_index_write_sii_value(
	                 &( mft_entry_data[ value_offset ] ),
	                 0x22334455UL,
	                 301,
	                 (uint64_t) INT64_MAX - 10,
	                 120,
	                 0,
	                 0 );

	value_offset += fsntfs_test_security_descriptor_index_write_sii_value(
	                 &( mft_entry_data[ value_offset ] ),
	                 0,
	                 0,
	                 0,
	                 0,
	                 LIBFSNTFS_INDEX_VALUE_FLAG_IS_LAST,
	                 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ node_offset + 0 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ node_offset + 4 ] ),
	 (uint32_t) ( value_offset - node_offset ) );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ node_offset + 8 ] ),
	 (uint32_t) ( value_offset - node_offset ) );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ node_offset + 12 ] ),
	 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 32 ] ),
	 0 );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 36 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 40 ] ),
	 4096 );
	mft_entry_data[ attr_offset + 44 ] = 1;

	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 0 ] ),
	 LIBFSNTFS_ATTRIBUTE_TYPE_INDEX_ROOT );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 4 ] ),
	 (uint32_t) ( value_offset - attr_offset ) );
	mft_entry_data[ attr_offset + 8 ] = 0;
	mft_entry_data[ attr_offset + 9 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ attr_offset + 10 ] ),
	 24 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ attr_offset + 14 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset + 16 ] ),
	 (uint32_t) ( value_offset - ( attr_offset + 32 ) ) );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ attr_offset + 20 ] ),
	 32 );
	mft_entry_data[ attr_offset + 24 ] = '$';
	mft_entry_data[ attr_offset + 26 ] = 'S';
	mft_entry_data[ attr_offset + 28 ] = 'I';
	mft_entry_data[ attr_offset + 30 ] = 'I';

	attr_offset = value_offset;

	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ attr_offset ] ),
	 LIBFSNTFS_ATTRIBUTE_TYPE_END_OF_ATTRIBUTES );
	attr_offset += 8;

	byte_stream_copy_from_uint32_little_endian(
	 &( mft_entry_data[ 24 ] ),
	 (uint32_t) attr_offset );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 48 ] ),
	 0x0002 );
	mft_entry_data[ 50 ] = mft_entry_data[ 510 ];
	mft_entry_data[ 51 ] = mft_entry_data[ 511 ];
	mft_entry_data[ 52 ] = mft_entry_data[ 1022 ];
	mft_entry_data[ 53 ] = mft_entry_data[ 1023 ];
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 510 ] ),
	 0x0002 );
	byte_stream_copy_from_uint16_little_endian(
	 &( mft_entry_data[ 1022 ] ),
	 0x0002 );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          disk_data,
	          16384,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->bytes_per_sector   = 512;
	io_handle->cluster_block_size = 4096;
	io_handle->mft_entry_size     = 1024;
	io_handle->index_entry_size   = 4096;

	result = libfsntfs_mft_attribute_initialize(
	          &data_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_attribute_read_data(
	          data_attribute,
	          io_handle,
	          sds_attribute_data,
	          80,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_entry_initialize(
	          &mft_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_entry_read_data(
	          mft_entry,
	          mft_entry_data,
	          1024,
	          9,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_entry_read_attributes_data(
	          mft_entry,
	          io_handle,
	          mft_entry_data,
	          1024,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_security_descriptor_index_initialize(
	          &security_descriptor_index,
	          io_handle,
	          file_io_handle,
	          data_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_security_descriptor_index_read_sii_index(
	          security_descriptor_index,
	          io_handle,
	          file_io_handle,
	          mft_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Lookup id 300 at offset 4918494846933117440: must not trigger signed overflow
	 */
	result = libfsntfs_security_descriptor_index_get_entry_by_identifier(
	          security_descriptor_index,
	          file_io_handle,
	          300,
	          &security_descriptor_values,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "security_descriptor_values",
	 security_descriptor_values );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_security_descriptor_values_free(
	          &security_descriptor_values,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "security_descriptor_values",
	 security_descriptor_values );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Lookup id 301 where data_offset + data_size > INT64_MAX
	 */
	result = libfsntfs_security_descriptor_index_get_entry_by_identifier(
	          security_descriptor_index,
	          file_io_handle,
	          301,
	          &security_descriptor_values,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "security_descriptor_values",
	 security_descriptor_values );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_security_descriptor_index_free(
	          &security_descriptor_index,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_entry_free(
	          &mft_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_mft_attribute_free(
	          &data_attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_io_handle_free(
	          &io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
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
	if( security_descriptor_values != NULL )
	{
		libfsntfs_security_descriptor_values_free(
		 &security_descriptor_values,
		 NULL );
	}
	if( security_descriptor_index != NULL )
	{
		libfsntfs_security_descriptor_index_free(
		 &security_descriptor_index,
		 NULL );
	}
	if( mft_entry != NULL )
	{
		libfsntfs_mft_entry_free(
		 &mft_entry,
		 NULL );
	}
	if( data_attribute != NULL )
	{
		libfsntfs_mft_attribute_free(
		 &data_attribute,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsntfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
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
	FSNTFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSNTFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

	FSNTFS_TEST_RUN(
	 "libfsntfs_security_descriptor_index_initialize",
	 fsntfs_test_security_descriptor_index_initialize );

	FSNTFS_TEST_RUN(
	 "libfsntfs_security_descriptor_index_free",
	 fsntfs_test_security_descriptor_index_free );

	FSNTFS_TEST_RUN(
	 "libfsntfs_security_descriptor_index_read_sii_index",
	 fsntfs_test_security_descriptor_index_read_and_get_entry );

	FSNTFS_TEST_RUN(
	 "libfsntfs_security_descriptor_index_large_sds_offset",
	 fsntfs_test_security_descriptor_index_large_sds_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

