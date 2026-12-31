/*
 * Tools info_handle type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "fsntfs_test_functions.h"
#include "fsntfs_test_libbfio.h"
#include "fsntfs_test_libcerror.h"
#include "fsntfs_test_libfsntfs.h"
#include "fsntfs_test_macros.h"
#include "fsntfs_test_memory.h"
#include "fsntfs_test_unused.h"

#include "../fsntfstools/digest_hash.h"
#include "../fsntfstools/fsntfstools_libfusn.h"
#include "../fsntfstools/info_handle.h"

/* Valid self-relative Windows Security Descriptor with Owner SID, Group SID,
 * DACL (1 ACCESS_ALLOWED ACE), and SACL (1 SYSTEM_AUDIT ACE)
 */
static uint8_t fsntfs_test_tools_info_handle_sd_data[ 104 ] = {
	/* Header (20 bytes): rev=1, control=0x8014 (SE_SELF_RELATIVE | SE_SACL_PRESENT | SE_DACL_PRESENT)
	 */
	0x01, 0x00, 0x14, 0x80,
	0x14, 0x00, 0x00, 0x00,
	0x20, 0x00, 0x00, 0x00,
	0x4c, 0x00, 0x00, 0x00,
	0x30, 0x00, 0x00, 0x00,
	/* Owner SID at offset 20 (12 bytes): S-1-5-18
	 */
	0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x12, 0x00, 0x00, 0x00,
	/* Group SID at offset 32 (16 bytes): S-1-5-32-544
	 */
	0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x20, 0x00, 0x00, 0x00, 0x20, 0x02, 0x00, 0x00,
	/* DACL at offset 48 (28 bytes): rev=2, size=28, count=1
	 */
	0x02, 0x00, 0x1c, 0x00, 0x01, 0x00, 0x00, 0x00,
	/* ACE 0 (20 bytes): ACCESS_ALLOWED (0x00), flags=0x03, size=20, mask=0x001f01ff, SID S-1-5-18
	 */
	0x00, 0x03, 0x14, 0x00, 0xff, 0x01, 0x1f, 0x00,
	0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x12, 0x00, 0x00, 0x00,
	/* SACL at offset 76 (28 bytes): rev=2, size=28, count=1
	 */
	0x02, 0x00, 0x1c, 0x00, 0x01, 0x00, 0x00, 0x00,
	/* ACE 0 (20 bytes): SYSTEM_AUDIT (0x02), flags=0x40, size=20, mask=0x00120089, SID S-1-5-18
	 */
	0x02, 0x40, 0x14, 0x00, 0x89, 0x00, 0x12, 0x00,
	0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x12, 0x00, 0x00, 0x00
};

/* Helper to write a resident attribute into an MFT entry buffer
 * Returns the aligned attribute size
 */
static size_t fsntfs_test_tools_write_resident_attribute(
               uint8_t *buffer,
               uint32_t attribute_type,
               uint16_t attribute_id,
               const uint8_t *value_data,
               size_t value_data_size )
{
	size_t attribute_size = 0;

	attribute_size = ( ( 24 + value_data_size ) + 7 ) & ~( (size_t) 7 );

	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 attribute_type );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 4 ] ),
	 (uint32_t) attribute_size );
	buffer[ 8 ] = 0;
	buffer[ 9 ] = 0;
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 10 ] ),
	 24 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 12 ] ),
	 0 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 14 ] ),
	 attribute_id );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 16 ] ),
	 (uint32_t) value_data_size );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 20 ] ),
	 24 );

	if( ( value_data != NULL )
	 && ( value_data_size > 0 ) )
	{
		if( memory_copy(
		     &( buffer[ 24 ] ),
		     value_data,
		     value_data_size ) == NULL )
		{
			return( 0 );
		}
	}
	return( attribute_size );
}

/* Helper to write a named resident attribute into an MFT entry buffer
 * Returns the aligned attribute size
 */
static size_t fsntfs_test_tools_write_named_resident_attribute(
               uint8_t *buffer,
               uint32_t attribute_type,
               uint16_t attribute_id,
               const char *name_ascii,
               size_t name_length,
               const uint8_t *value_data,
               size_t value_data_size )
{
	size_t attribute_size = 0;
	size_t char_index     = 0;
	size_t data_offset    = 0;

	data_offset    = ( 24 + ( name_length * 2 ) + 7 ) & ~( (size_t) 7 );
	attribute_size = ( data_offset + value_data_size + 7 ) & ~( (size_t) 7 );

	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 attribute_type );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 4 ] ),
	 (uint32_t) attribute_size );
	buffer[ 8 ] = 0;
	buffer[ 9 ] = (uint8_t) name_length;
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 10 ] ),
	 24 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 12 ] ),
	 0 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 14 ] ),
	 attribute_id );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 16 ] ),
	 (uint32_t) value_data_size );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 20 ] ),
	 (uint16_t) data_offset );

	for( char_index = 0;
	     char_index < name_length;
	     char_index++ )
	{
		buffer[ 24 + ( char_index * 2 ) ]     = (uint8_t) name_ascii[ char_index ];
		buffer[ 24 + ( char_index * 2 ) + 1 ] = 0;
	}
	if( ( value_data != NULL )
	 && ( value_data_size > 0 ) )
	{
		if( memory_copy(
		     &( buffer[ data_offset ] ),
		     value_data,
		     value_data_size ) == NULL )
		{
			return( 0 );
		}
	}
	return( attribute_size );
}

/* Helper to enrich synthetic NTFS volume with USN record, $ATTRIBUTE_LIST,
 * $OBJECT_ID, inline $SECURITY_DESCRIPTOR, $BITMAP, and full volume flags
 * Returns 1 if successful or -1 on error
 */
static int fsntfs_test_tools_build_rich_ntfs_volume(
            uint8_t *volume_data,
            size_t volume_data_size )
{
	uint8_t attr_list_buf[ 64 ];
	uint8_t bitmap_buf[ 8 ];
	uint8_t file_name_buf[ 88 ];
	uint8_t ns_file_name_buf[ 68 ];
	uint8_t object_id_buf[ 64 ];
	uint8_t std_info_buf[ 72 ];
	uint8_t wof_reparse_buf[ 24 ];

	uint8_t *entry_data    = NULL;
	uint8_t *usn_data      = NULL;
	uint8_t *vol_entry     = NULL;
	size_t attr_offset     = 0;
	size_t byte_index      = 0;
	uint32_t attr_len      = 0;
	uint32_t attr_type     = 0;
	uint16_t val_off       = 0;
	uint8_t namespace_val  = 0;
	int result             = 0;

	result = fsntfs_test_build_synthetic_ntfs_volume(
	          volume_data,
	          volume_data_size );

	if( result != 1 )
	{
		return( -1 );
	}
	/* Set all 7 volume information flags (0x803f) in MFT entry 3 ($Volume)
	 */
	vol_entry   = &( volume_data[ 4096 + ( 3 * 1024 ) ] );
	attr_offset = 56;

	while( attr_offset + 24 < 510 )
	{
		byte_stream_copy_to_uint32_little_endian(
		 &( vol_entry[ attr_offset ] ),
		 attr_type );

		if( attr_type == 0xffffffffUL )
		{
			break;
		}
		byte_stream_copy_to_uint32_little_endian(
		 &( vol_entry[ attr_offset + 4 ] ),
		 attr_len );

		if( attr_len < 16 )
		{
			break;
		}
		if( attr_type == 0x70 )
		{
			byte_stream_copy_to_uint16_little_endian(
			 &( vol_entry[ attr_offset + 20 ] ),
			 val_off );

			byte_stream_copy_from_uint16_little_endian(
			 &( vol_entry[ attr_offset + val_off + 10 ] ),
			 0x803f );

			break;
		}
		attr_offset += attr_len;
	}
	/* Enrich Cluster 5 (offset 20480): full 76-byte USN v2 record with filename "usn.txt"
	 */
	usn_data = &( volume_data[ 20480 ] );

	if( memory_set(
	     usn_data,
	     0,
	     80 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( usn_data[ 0 ] ),
	 76 );
	byte_stream_copy_from_uint16_little_endian(
	 &( usn_data[ 4 ] ),
	 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( usn_data[ 6 ] ),
	 0 );
	byte_stream_copy_from_uint64_little_endian(
	 &( usn_data[ 8 ] ),
	 ( (uint64_t) 1 << 48 ) | 11 );
	byte_stream_copy_from_uint64_little_endian(
	 &( usn_data[ 16 ] ),
	 ( (uint64_t) 1 << 48 ) | 5 );
	byte_stream_copy_from_uint64_little_endian(
	 &( usn_data[ 24 ] ),
	 (uint64_t) 1024 );
	byte_stream_copy_from_uint64_little_endian(
	 &( usn_data[ 32 ] ),
	 (uint64_t) 0x01d4a4eb5d83bc73ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( usn_data[ 40 ] ),
	 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( usn_data[ 44 ] ),
	 0x00000007UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( usn_data[ 48 ] ),
	 256 );
	byte_stream_copy_from_uint32_little_endian(
	 &( usn_data[ 52 ] ),
	 0x00000020UL );
	byte_stream_copy_from_uint16_little_endian(
	 &( usn_data[ 56 ] ),
	 14 );
	byte_stream_copy_from_uint16_little_endian(
	 &( usn_data[ 58 ] ),
	 60 );
	usn_data[ 60 ] = 'u';
	usn_data[ 62 ] = 's';
	usn_data[ 64 ] = 'n';
	usn_data[ 66 ] = '.';
	usn_data[ 68 ] = 't';
	usn_data[ 70 ] = 'x';
	usn_data[ 72 ] = 't';

	/* Build MFT Entry 4 with $STANDARD_INFORMATION, $ATTRIBUTE_LIST, $FILE_NAME,
	 * $OBJECT_ID, inline $SECURITY_DESCRIPTOR, and $BITMAP
	 */
	entry_data = &( volume_data[ 4096 + ( 4 * 1024 ) ] );

	if( memory_set(
	     entry_data,
	     0,
	     1024 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     entry_data,
	     "FILE",
	     4 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 4 ] ),
	 48 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 6 ] ),
	 3 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 16 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 18 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 20 ] ),
	 56 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 22 ] ),
	 0x0001 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ 28 ] ),
	 1024 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ 44 ] ),
	 4 );

	if( memory_set(
	     std_info_buf,
	     0,
	     sizeof( std_info_buf ) ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( std_info_buf[ 0 ] ),
	 (uint64_t) 0x01d4a4eb5d83bc73ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( std_info_buf[ 8 ] ),
	 (uint64_t) 0x01d4a4eb5d83bc73ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( std_info_buf[ 16 ] ),
	 (uint64_t) 0x01d4a4eb5d83bc73ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( std_info_buf[ 24 ] ),
	 (uint64_t) 0x01d4a4eb5d83bc73ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( std_info_buf[ 32 ] ),
	 0x00000021UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( std_info_buf[ 52 ] ),
	 256 );

	/* Attribute list referencing entry 4's $STANDARD_INFORMATION (0x10) and $FILE_NAME (0x30)
	 */
	if( memory_set(
	     attr_list_buf,
	     0,
	     sizeof( attr_list_buf ) ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( attr_list_buf[ 0 ] ),
	 0x10 );
	byte_stream_copy_from_uint16_little_endian(
	 &( attr_list_buf[ 4 ] ),
	 32 );
	attr_list_buf[ 7 ] = 26;
	byte_stream_copy_from_uint64_little_endian(
	 &( attr_list_buf[ 16 ] ),
	 ( (uint64_t) 1 << 48 ) | 4 );
	byte_stream_copy_from_uint16_little_endian(
	 &( attr_list_buf[ 24 ] ),
	 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( attr_list_buf[ 32 ] ),
	 0x30 );
	byte_stream_copy_from_uint16_little_endian(
	 &( attr_list_buf[ 36 ] ),
	 32 );
	attr_list_buf[ 38 ] = 3;
	attr_list_buf[ 39 ] = 26;
	byte_stream_copy_from_uint64_little_endian(
	 &( attr_list_buf[ 48 ] ),
	 ( (uint64_t) 1 << 48 ) | 4 );
	byte_stream_copy_from_uint16_little_endian(
	 &( attr_list_buf[ 56 ] ),
	 2 );
	attr_list_buf[ 58 ] = 'a';
	attr_list_buf[ 60 ] = 'd';
	attr_list_buf[ 62 ] = 's';

	/* $FILE_NAME "extra.bin" (9 chars)
	 */
	if( memory_set(
	     file_name_buf,
	     0,
	     sizeof( file_name_buf ) ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( file_name_buf[ 0 ] ),
	 ( (uint64_t) 1 << 48 ) | 5 );
	byte_stream_copy_from_uint64_little_endian(
	 &( file_name_buf[ 8 ] ),
	 (uint64_t) 0x01d4a4eb5d83bc73ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( file_name_buf[ 16 ] ),
	 (uint64_t) 0x01d4a4eb5d83bc73ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( file_name_buf[ 24 ] ),
	 (uint64_t) 0x01d4a4eb5d83bc73ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( file_name_buf[ 32 ] ),
	 (uint64_t) 0x01d4a4eb5d83bc73ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( file_name_buf[ 56 ] ),
	 0x00000020UL );
	file_name_buf[ 64 ] = 9;
	file_name_buf[ 65 ] = 3;
	file_name_buf[ 66 ] = 'e';
	file_name_buf[ 68 ] = 'x';
	file_name_buf[ 70 ] = 't';
	file_name_buf[ 72 ] = 'r';
	file_name_buf[ 74 ] = 'a';
	file_name_buf[ 76 ] = '.';
	file_name_buf[ 78 ] = 'b';
	file_name_buf[ 80 ] = 'i';
	file_name_buf[ 82 ] = 'n';

	/* $OBJECT_ID (64 bytes: 4 GUIDs)
	 */
	for( byte_index = 0;
	     byte_index < 64;
	     byte_index++ )
	{
		object_id_buf[ byte_index ] = (uint8_t) ( byte_index + 1 );
	}
	/* $BITMAP (8 bytes)
	 */
	bitmap_buf[ 0 ] = 0x55;
	bitmap_buf[ 1 ] = 0xaa;
	bitmap_buf[ 2 ] = 0x0f;
	bitmap_buf[ 3 ] = 0xf0;
	bitmap_buf[ 4 ] = 0x00;
	bitmap_buf[ 5 ] = 0xff;
	bitmap_buf[ 6 ] = 0x01;
	bitmap_buf[ 7 ] = 0x80;

	attr_offset  = 56;
	attr_offset += fsntfs_test_tools_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x10,
	                0,
	                std_info_buf,
	                72 );
	attr_offset += fsntfs_test_tools_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x20,
	                1,
	                attr_list_buf,
	                64 );
	attr_offset += fsntfs_test_tools_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x30,
	                2,
	                file_name_buf,
	                84 );
	attr_offset += fsntfs_test_tools_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x40,
	                3,
	                object_id_buf,
	                64 );
	attr_offset += fsntfs_test_tools_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x50,
	                4,
	                fsntfs_test_tools_info_handle_sd_data,
	                sizeof( fsntfs_test_tools_info_handle_sd_data ) );
	attr_offset += fsntfs_test_tools_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0xb0,
	                5,
	                bitmap_buf,
	                8 );

	/* Add $FILE_NAME attributes with namespaces 0 (POSIX), 1 (Windows), 2 (DOS), 4 (unknown)
	 */
	for( namespace_val = 0;
	     namespace_val <= 4;
	     namespace_val++ )
	{
		if( namespace_val == 3 )
		{
			continue;
		}
		if( memory_copy(
		     ns_file_name_buf,
		     file_name_buf,
		     64 ) == NULL )
		{
			return( -1 );
		}
		ns_file_name_buf[ 64 ] = 1;
		ns_file_name_buf[ 65 ] = namespace_val;
		ns_file_name_buf[ 66 ] = (uint8_t) ( 'a' + namespace_val );
		ns_file_name_buf[ 67 ] = 0;

		attr_offset += fsntfs_test_tools_write_resident_attribute(
		                &( entry_data[ attr_offset ] ),
		                0x30,
		                (uint16_t) ( 6 + namespace_val ),
		                ns_file_name_buf,
		                68 );
	}

	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ attr_offset ] ),
	 0xffffffffUL );
	attr_offset += 8;

	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ 24 ] ),
	 (uint32_t) attr_offset );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 48 ] ),
	 0x0002 );
	entry_data[ 50 ] = entry_data[ 510 ];
	entry_data[ 51 ] = entry_data[ 511 ];
	entry_data[ 52 ] = entry_data[ 1022 ];
	entry_data[ 53 ] = entry_data[ 1023 ];
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 510 ] ),
	 0x0002 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 1022 ] ),
	 0x0002 );

	/* Build MFT Entry 2 with WOF reparse points (compression methods 0..4),
	 * named $BITMAP "$I30", $LOGGED_UTILITY_STREAM, and resident $DATA
	 */
	entry_data = &( volume_data[ 4096 + ( 2 * 1024 ) ] );

	if( memory_set(
	     entry_data,
	     0,
	     1024 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     entry_data,
	     "FILE",
	     4 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 4 ] ),
	 48 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 6 ] ),
	 3 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 16 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 18 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 20 ] ),
	 56 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 22 ] ),
	 0x0001 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ 28 ] ),
	 1024 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ 44 ] ),
	 2 );

	attr_offset  = 56;
	attr_offset += fsntfs_test_tools_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x10,
	                0,
	                std_info_buf,
	                72 );
	ns_file_name_buf[ 64 ] = 1;
	ns_file_name_buf[ 65 ] = 3;
	ns_file_name_buf[ 66 ] = 'w';
	ns_file_name_buf[ 67 ] = 0;

	attr_offset += fsntfs_test_tools_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x30,
	                1,
	                ns_file_name_buf,
	                68 );
	attr_offset += fsntfs_test_tools_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x80,
	                2,
	                (const uint8_t *) "Hello WOF!",
	                10 );
	attr_offset += fsntfs_test_tools_write_named_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0xb0,
	                3,
	                "$I30",
	                4,
	                bitmap_buf,
	                8 );

	if( memory_set(
	     wof_reparse_buf,
	     0,
	     sizeof( wof_reparse_buf ) ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( wof_reparse_buf[ 0 ] ),
	 0x80000017UL );
	byte_stream_copy_from_uint16_little_endian(
	 &( wof_reparse_buf[ 4 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( wof_reparse_buf[ 8 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( wof_reparse_buf[ 12 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( wof_reparse_buf[ 16 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( wof_reparse_buf[ 20 ] ),
	 0 );

	attr_offset += fsntfs_test_tools_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0xc0,
	                4,
	                wof_reparse_buf,
	                24 );

	attr_offset += fsntfs_test_tools_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x100,
	                5,
	                bitmap_buf,
	                8 );

	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ attr_offset ] ),
	 0xffffffffUL );
	attr_offset += 8;

	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ 24 ] ),
	 (uint32_t) attr_offset );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 48 ] ),
	 0x0002 );
	entry_data[ 50 ] = entry_data[ 510 ];
	entry_data[ 51 ] = entry_data[ 511 ];
	entry_data[ 52 ] = entry_data[ 1022 ];
	entry_data[ 53 ] = entry_data[ 1023 ];
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 510 ] ),
	 0x0002 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 1022 ] ),
	 0x0002 );

	return( 1 );
}

/* Tests the fsntfstools_system_string_copy_decimal_to_integer_64_bit function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_info_handle_copy_decimal_to_integer_64_bit(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = fsntfstools_system_string_copy_decimal_to_integer_64_bit(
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

	result = fsntfstools_system_string_copy_decimal_to_integer_64_bit(
	          _SYSTEM_STRING( "+42" ),
	          4,
	          &value_64bit,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 42 );

	result = fsntfstools_system_string_copy_decimal_to_integer_64_bit(
	          _SYSTEM_STRING( "-5" ),
	          3,
	          &value_64bit,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = fsntfstools_system_string_copy_decimal_to_integer_64_bit(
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

	result = fsntfstools_system_string_copy_decimal_to_integer_64_bit(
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

	result = fsntfstools_system_string_copy_decimal_to_integer_64_bit(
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

	result = fsntfstools_system_string_copy_decimal_to_integer_64_bit(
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

	result = fsntfstools_system_string_copy_decimal_to_integer_64_bit(
	          _SYSTEM_STRING( "12x4" ),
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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FSNTFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	info_handle = NULL;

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
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		fsntfs_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fsntfs_test_memset_attempts_before_fail != -1 )
		{
			fsntfs_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

/* Tests info_handle flag, description, filetime, name, security descriptor, and USN printers
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_info_handle_helper_fprint(
     void )
{
	uint32_t attribute_types[ 17 ] = {
		0x00000010UL, 0x00000020UL, 0x00000030UL, 0x00000040UL,
		0x00000050UL, 0x00000060UL, 0x00000070UL, 0x00000080UL,
		0x00000090UL, 0x000000a0UL, 0x000000b0UL, 0x000000c0UL,
		0x000000d0UL, 0x000000e0UL, 0x000000f0UL, 0x00000100UL,
		0x00009999UL };

	FILE *file_stream          = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	const char *description    = NULL;
	uint8_t entry_type         = 0;
	int index                  = 0;
	int result                 = 0;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_info_handle.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	/* Exercise flag printers with all bits set
	 */
	info_handle_file_attribute_flags_fprint(
	 0xffffffffUL,
	 file_stream );

	info_handle_volume_information_flags_fprint(
	 0xffff,
	 file_stream );

	info_handle_usn_record_update_reason_flags_fprint(
	 0xffffffffUL,
	 file_stream );

	info_handle_usn_record_update_source_flags_fprint(
	 0xffffffffUL,
	 file_stream );

	/* Exercise ACE type and attribute type description lookup switches
	 */
	for( entry_type = 0;
	     entry_type < 0x16;
	     entry_type++ )
	{
		description = info_handle_get_access_control_entry_type(
		               entry_type );

		FSNTFS_TEST_ASSERT_IS_NOT_NULL(
		 "description",
		 description );
	}
	for( index = 0;
	     index < 17;
	     index++ )
	{
		description = info_handle_get_attribute_type_description(
		               attribute_types[ index ] );

		FSNTFS_TEST_ASSERT_IS_NOT_NULL(
		 "description",
		 description );
	}
	/* Initialize info_handle with redirected notify & bodyfile streams
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream   = file_stream;
	info_handle->bodyfile_stream = file_stream;

	/* Test info_handle_name_value_fprint & info_handle_bodyfile_name_value_fprint
	 */
	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "hello\nworld" ),
	          11,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_name_value_fprint(
	          NULL,
	          _SYSTEM_STRING( "hello" ),
	          5,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bodyfile_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "hello|world\\test" ),
	          16,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_bodyfile_name_value_fprint(
	          NULL,
	          _SYSTEM_STRING( "hello" ),
	          5,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test info_handle_filetime_value_fprint
	 */
	result = info_handle_filetime_value_fprint(
	          info_handle,
	          "\tTime\t\t\t\t",
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_filetime_value_fprint(
	          info_handle,
	          "\tTime\t\t\t\t",
	          0x01d4a4eb5d83bc73ULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_filetime_value_fprint(
	          NULL,
	          "\tTime",
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test info_handle_security_descriptor_fprint (Owner + Group + DACL + SACL)
	 */
	result = info_handle_security_descriptor_fprint(
	          info_handle,
	          fsntfs_test_tools_info_handle_sd_data,
	          sizeof( fsntfs_test_tools_info_handle_sd_data ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_security_descriptor_fprint(
	          NULL,
	          fsntfs_test_tools_info_handle_sd_data,
	          sizeof( fsntfs_test_tools_info_handle_sd_data ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_security_descriptor_fprint(
	          info_handle,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test error cases on NULL info_handle for all high-level fprint functions
	 */
	result = info_handle_signal_abort(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          NULL,
	          _SYSTEM_STRING( "test" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "bad" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "test" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close_input(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_volume_fprint(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_mft_entries_fprint(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_mft_entry_fprint(
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bodyfile_mft_entry_fprint(
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_path(
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_usn_change_journal_fprint(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_usn_record_fprint(
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_calculate_md5(
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_attribute_fprint(
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_value_fprint(
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          NULL,
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_attribute_list_attribute_fprint(
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_attribute_list_attribute_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bitmap_attribute_fprint(
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bitmap_attribute_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_data_attribute_fprint(
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_data_attribute_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_name_attribute_fprint(
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_name_attribute_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_object_identifier_attribute_fprint(
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_object_identifier_attribute_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_reparse_point_attribute_fprint(
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_reparse_point_attribute_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_security_descriptor_attribute_fprint(
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_security_descriptor_attribute_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_standard_information_attribute_fprint(
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_standard_information_attribute_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_volume_information_attribute_fprint(
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_volume_information_attribute_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_volume_name_attribute_fprint(
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_volume_name_attribute_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bodyfile_file_name_attribute_fprint(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bodyfile_file_name_attribute_fprint(
	          info_handle,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bodyfile_i30_entry_fprint(
	          NULL,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bodyfile_i30_entry_fprint(
	          info_handle,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bodyfile_index_root_attribute_fprint(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bodyfile_index_root_attribute_fprint(
	          info_handle,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bodyfile_file_entry_value_fprint(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bodyfile_file_entry_value_fprint(
	          info_handle,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_usn_record_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          NULL,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_attribute_fprint(
	          info_handle,
	          NULL,
	          NULL,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_value_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint(
	          info_handle,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          NULL,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Restore bodyfile_stream to NULL before freeing so file_stream isn't double-closed
	 */
	info_handle->bodyfile_stream = NULL;
	info_handle->notify_stream   = stdout;

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_UNLINK )
	unlink(
	 "fsntfs_test_tools_info_handle.log" );
#endif

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle->bodyfile_stream = NULL;
		info_handle->notify_stream   = stdout;

		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
#if defined( HAVE_UNLINK )
	unlink(
	 "fsntfs_test_tools_info_handle.log" );
#endif
	return( 0 );
}

#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )

/* Tests info_handle operations on a rich synthetic NTFS volume and $MFT file
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_info_handle_synthetic_volume_and_mft(
     void )
{
	char temp_mft_filename[ 64 ];
	char temp_vol_filename[ 64 ];
	uint8_t volume_data[ 32768 ];

	FILE *file_stream          = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int mft_file_created       = 0;
	int result                 = 0;
	int vol_file_created       = 0;

	result = fsntfs_test_tools_build_rich_ntfs_volume(
	          volume_data,
	          32768 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsntfs_test_create_temp_file(
	          temp_vol_filename,
	          64,
	          volume_data,
	          32768,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vol_file_created = 1;

	result = fsntfs_test_create_temp_file(
	          temp_mft_filename,
	          64,
	          &( volume_data[ 4096 ] ),
	          12288,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	mft_file_created = 1;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_info_handle_vol.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	/* 1. Test with full synthetic NTFS volume (text output mode)
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = file_stream;

	result = info_handle_open_input(
	          info_handle,
	          temp_vol_filename,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_mft_entries_fprint(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test out-of-bounds MFT entry (prints error & returns 0)
	 */
	result = info_handle_mft_entry_fprint(
	          info_handle,
	          999,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "\\\\test.txt" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "\\\\test.txt:ads" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "\\\\sub" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "\\\\" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "\\\\nonexistent.txt" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_usn_change_journal_fprint(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 2. Test bodyfile output mode (both MFT entries and file system hierarchy with MD5)
	 */
	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsntfs_test_tools_info_handle.bodyfile" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_mft_entries_fprint(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_bodyfile_mft_entry_fprint(
	          info_handle,
	          999,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 3. Test with $MFT metadata file directly
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = file_stream;

	result = info_handle_open_input(
	          info_handle,
	          temp_mft_filename,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_mft_entries_fprint(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsntfs_test_tools_info_handle.bodyfile" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_mft_entries_fprint(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	unlink(
	 "fsntfs_test_tools_info_handle.bodyfile" );
	unlink(
	 "fsntfs_test_tools_info_handle_vol.log" );
	unlink(
	 temp_mft_filename );
	unlink(
	 temp_vol_filename );

	mft_file_created = 0;
	vol_file_created = 0;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle->notify_stream = stdout;

		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	unlink(
	 "fsntfs_test_tools_info_handle.bodyfile" );
	unlink(
	 "fsntfs_test_tools_info_handle_vol.log" );

	if( mft_file_created != 0 )
	{
		unlink(
		 temp_mft_filename );
	}
	if( vol_file_created != 0 )
	{
		unlink(
		 temp_vol_filename );
	}
	return( 0 );
}

/* Tests info_handle error and memory allocation failure paths
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_info_handle_memory_and_edge_cases(
     void )
{
	char temp_bad_filename[ 64 ];
	char temp_mft_filename[ 64 ];
	char temp_nousn_filename[ 64 ];
	char temp_vol_filename[ 64 ];
	char temp_wof_filename[ 64 ];
	uint8_t bad_data[ 512 ];
	uint8_t volume_data[ 32768 ];

	FILE *file_stream                  = NULL;
	info_handle_t *info_handle         = NULL;
	libcerror_error_t *error           = NULL;
	libfsntfs_file_entry_t *file_entry = NULL;
	uint8_t *extend_entry              = NULL;
	uint8_t *wof_entry                 = NULL;
	size_t byte_index                  = 0;
	uint32_t wof_method                = 0;
	int bad_file_created               = 0;
	int mft_file_created               = 0;
	int nousn_file_created             = 0;
	int result                         = 0;
	int vol_file_created               = 0;

#if defined( HAVE_FSNTFS_TEST_MEMORY )
	char md5_string[ 64 ];

	uint64_t mft_entries[ 6 ]          = { 2, 3, 4, 5, 9, 11 };
	int entry_idx                      = 0;
	int test_number                    = 0;
#endif

	result = fsntfs_test_tools_build_rich_ntfs_volume(
	          volume_data,
	          32768 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsntfs_test_create_temp_file(
	          temp_vol_filename,
	          64,
	          volume_data,
	          32768,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vol_file_created = 1;

	result = fsntfs_test_create_temp_file(
	          temp_mft_filename,
	          64,
	          &( volume_data[ 4096 ] ),
	          12288,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	mft_file_created = 1;

	/* Create a volume without $UsnJrnl by renaming $UsnJrnl in MFT entry 7 ($Extend)
	 */
	extend_entry = &( volume_data[ 4096 + ( 7 * 1024 ) ] );

	for( byte_index = 0;
	     byte_index + 16 < 1024;
	     byte_index++ )
	{
		if( ( extend_entry[ byte_index ] == '$' )
		 && ( extend_entry[ byte_index + 1 ] == 0 )
		 && ( extend_entry[ byte_index + 2 ] == 'U' )
		 && ( extend_entry[ byte_index + 3 ] == 0 )
		 && ( extend_entry[ byte_index + 4 ] == 's' )
		 && ( extend_entry[ byte_index + 5 ] == 0 ) )
		{
			extend_entry[ byte_index + 2 ] = 'X';
		}
	}
	result = fsntfs_test_create_temp_file(
	          temp_nousn_filename,
	          64,
	          volume_data,
	          32768,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	nousn_file_created = 1;

	if( memory_set(
	     bad_data,
	     0,
	     sizeof( bad_data ) ) == NULL )
	{
		goto on_error;
	}
	result = fsntfs_test_create_temp_file(
	          temp_bad_filename,
	          64,
	          bad_data,
	          sizeof( bad_data ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	bad_file_created = 1;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsntfs_test_tools_info_handle_mem.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	/* Test open_input with invalid/corrupt file
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = file_stream;

	result = info_handle_open_input(
	          info_handle,
	          temp_bad_filename,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test volume without $UsnJrnl (hits "USN change journal: N/A")
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = file_stream;

	result = info_handle_open_input(
	          info_handle,
	          temp_nousn_filename,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_usn_change_journal_fprint(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test WOF compression methods 1, 2, 3, and 4 on MFT entry 2
	 */
	wof_entry = &( volume_data[ 4096 + ( 2 * 1024 ) ] );

	for( wof_method = 1;
	     wof_method <= 4;
	     wof_method++ )
	{
		for( byte_index = 56;
		     byte_index + 24 < 500;
		     byte_index++ )
		{
			if( ( wof_entry[ byte_index ] == 0x17 )
			 && ( wof_entry[ byte_index + 1 ] == 0x00 )
			 && ( wof_entry[ byte_index + 2 ] == 0x00 )
			 && ( wof_entry[ byte_index + 3 ] == 0x80 ) )
			{
				byte_stream_copy_from_uint32_little_endian(
				 &( wof_entry[ byte_index + 20 ] ),
				 wof_method );

				break;
			}
		}
		result = fsntfs_test_create_temp_file(
		          temp_wof_filename,
		          64,
		          volume_data,
		          32768,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		info_handle->notify_stream = file_stream;

		result = info_handle_open_input(
		          info_handle,
		          temp_wof_filename,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_mft_entry_fprint(
		          info_handle,
		          2,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_close_input(
		          info_handle,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = info_handle_free(
		          &info_handle,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		unlink(
		 temp_wof_filename );
	}

#if defined( HAVE_FSNTFS_TEST_MEMORY )
	/* Test malloc failures in info_handle_open_input (volume)
	 */
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		result = info_handle_initialize(
		          &info_handle,
		          1,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		info_handle->notify_stream = file_stream;

		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_open_input(
		          info_handle,
		          temp_vol_filename,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			info_handle_close_input(
			 info_handle,
			 NULL );
			info_handle_free(
			 &info_handle,
			 NULL );

			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		info_handle_close_input(
		 info_handle,
		 NULL );
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	/* Test malloc failures in info_handle_open_input ($MFT)
	 */
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		result = info_handle_initialize(
		          &info_handle,
		          1,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		info_handle->notify_stream = file_stream;

		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_open_input(
		          info_handle,
		          temp_mft_filename,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			info_handle_close_input(
			 info_handle,
			 NULL );
			info_handle_free(
			 &info_handle,
			 NULL );

			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		info_handle_close_input(
		 info_handle,
		 NULL );
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	/* Open valid rich volume once for fprint malloc-fail tests
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = file_stream;

	result = info_handle_open_input(
	          info_handle,
	          temp_vol_filename,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test malloc failures in info_handle_security_descriptor_fprint
	 */
	for( test_number = 0;
	     test_number < 40;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_security_descriptor_fprint(
		          info_handle,
		          fsntfs_test_tools_info_handle_sd_data,
		          sizeof( fsntfs_test_tools_info_handle_sd_data ),
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	/* Test malloc failures in info_handle_volume_fprint
	 */
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_volume_fprint(
		          info_handle,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	/* Test direct info_handle_file_entry_calculate_md5 (valid + errors + malloc fail)
	 */
	result = libfsntfs_volume_get_file_entry_by_index(
	          info_handle->input_volume,
	          2,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          sizeof( md5_string ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          NULL,
	          sizeof( md5_string ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          10,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_calculate_md5(
		          info_handle,
		          file_entry,
		          md5_string,
		          sizeof( md5_string ),
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test malloc failures in info_handle_mft_entry_fprint on rich entries
	 */
	for( entry_idx = 0;
	     entry_idx < 6;
	     entry_idx++ )
	{
		for( test_number = 0;
		     test_number < 250;
		     test_number++ )
		{
			fsntfs_test_malloc_attempts_before_fail = test_number;

			result = info_handle_mft_entry_fprint(
			          info_handle,
			          mft_entries[ entry_idx ],
			          &error );

			if( fsntfs_test_malloc_attempts_before_fail != -1 )
			{
				fsntfs_test_malloc_attempts_before_fail = -1;

				if( error != NULL )
				{
					libcerror_error_free(
					 &error );
				}
				break;
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
	}
	/* Test malloc failures in info_handle_file_entry_fprint_by_path
	 */
	for( test_number = 0;
	     test_number < 40;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_fprint_by_path(
		          info_handle,
		          _SYSTEM_STRING( "\\\\test.txt" ),
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	/* Test malloc failures in info_handle_file_system_hierarchy_fprint (text mode)
	 */
	for( test_number = 0;
	     test_number < 250;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint(
		          info_handle,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	/* Test malloc failures in info_handle_usn_change_journal_fprint
	 */
	for( test_number = 0;
	     test_number < 40;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_usn_change_journal_fprint(
		          info_handle,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	/* Switch to bodyfile mode (with calculate_md5 = 1) and test malloc failures
	 */
	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsntfs_test_tools_info_handle_mem.bodyfile" ),
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( entry_idx = 0;
	     entry_idx < 6;
	     entry_idx++ )
	{
		for( test_number = 0;
		     test_number < 250;
		     test_number++ )
		{
			fsntfs_test_malloc_attempts_before_fail = test_number;

			result = info_handle_bodyfile_mft_entry_fprint(
			          info_handle,
			          mft_entries[ entry_idx ],
			          &error );

			if( fsntfs_test_malloc_attempts_before_fail != -1 )
			{
				fsntfs_test_malloc_attempts_before_fail = -1;

				if( error != NULL )
				{
					libcerror_error_free(
					 &error );
				}
				break;
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
	}
	for( test_number = 0;
	     test_number < 250;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint(
		          info_handle,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif /* defined( HAVE_FSNTFS_TEST_MEMORY ) */

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	unlink(
	 "fsntfs_test_tools_info_handle_mem.bodyfile" );
	unlink(
	 "fsntfs_test_tools_info_handle_mem.log" );
	unlink(
	 temp_bad_filename );
	unlink(
	 temp_nousn_filename );
	unlink(
	 temp_mft_filename );
	unlink(
	 temp_vol_filename );

	bad_file_created   = 0;
	nousn_file_created = 0;
	mft_file_created   = 0;
	vol_file_created   = 0;

	return( 1 );

on_error:
#if defined( HAVE_FSNTFS_TEST_MEMORY )
	fsntfs_test_malloc_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( info_handle != NULL )
	{
		info_handle->notify_stream = stdout;

		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	unlink(
	 "fsntfs_test_tools_info_handle_mem.bodyfile" );
	unlink(
	 "fsntfs_test_tools_info_handle_mem.log" );

	if( bad_file_created != 0 )
	{
		unlink(
		 temp_bad_filename );
	}
	if( nousn_file_created != 0 )
	{
		unlink(
		 temp_nousn_filename );
	}
	if( mft_file_created != 0 )
	{
		unlink(
		 temp_mft_filename );
	}
	if( vol_file_created != 0 )
	{
		unlink(
		 temp_vol_filename );
	}
	return( 0 );
}

#endif /* defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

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
	 "fsntfstools_system_string_copy_decimal_to_integer_64_bit",
	 fsntfs_test_tools_info_handle_copy_decimal_to_integer_64_bit );

	FSNTFS_TEST_RUN(
	 "info_handle_initialize",
	 fsntfs_test_tools_info_handle_initialize );

	FSNTFS_TEST_RUN(
	 "info_handle_free",
	 fsntfs_test_tools_info_handle_free );

	FSNTFS_TEST_RUN(
	 "info_handle_helper_fprint",
	 fsntfs_test_tools_info_handle_helper_fprint );

#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )

	FSNTFS_TEST_RUN(
	 "info_handle_synthetic_volume_and_mft",
	 fsntfs_test_tools_info_handle_synthetic_volume_and_mft );

	FSNTFS_TEST_RUN(
	 "info_handle_memory_and_edge_cases",
	 fsntfs_test_tools_info_handle_memory_and_edge_cases );

#endif /* defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
