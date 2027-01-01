/*
 * BZip decompression testing program
 *
 * Copyright (C) 2012-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "modi_test_libcerror.h"
#include "modi_test_libcnotify.h"
#include "modi_test_macros.h"
#include "modi_test_memory.h"
#include "modi_test_unused.h"

#include "../libmodi/libmodi_bit_stream.h"
#include "../libmodi/libmodi_bzip.h"
#include "../libmodi/libmodi_huffman_tree.h"

/* Define to make modi_test_bzip generate verbose output
#define MODI_TEST_BZIP_VERBOSE
 */

uint8_t modi_test_bzip_compressed_data1[ 117 ] = {
	0x42, 0x5a, 0x68, 0x31, 0x31, 0x41, 0x59, 0x26, 0x53, 0x59, 0x5a, 0x55, 0xc4, 0x1e, 0x00,
	0x00, 0x0c, 0x5f, 0x80, 0x20, 0x00, 0x40, 0x84, 0x00, 0x00, 0x80, 0x20, 0x40, 0x00, 0x2f,
	0x6c, 0xdc, 0x80, 0x20, 0x00, 0x48, 0x4a, 0x9a, 0x4c, 0xd5, 0x53, 0xfc, 0x69, 0xa5, 0x53,
	0xff, 0x55, 0x3f, 0x69, 0x50, 0x15, 0x48, 0x95, 0x4f, 0xff, 0x55, 0x51, 0xff, 0xaa, 0xa0,
	0xff, 0xf5, 0x55, 0x31, 0xff, 0xaa, 0xa7, 0xfb, 0x4b, 0x34, 0xc9, 0xb8, 0x38, 0xff, 0x16,
	0x14, 0x56, 0x5a, 0xe2, 0x8b, 0x9d, 0x50, 0xb9, 0x00, 0x81, 0x1a, 0x91, 0xfa, 0x25, 0x4f,
	0x08, 0x5f, 0x4b, 0x5f, 0x53, 0x92, 0x4b, 0x11, 0xc5, 0x22, 0x92, 0xd9, 0x50, 0x56, 0x6b,
	0x6f, 0x9e, 0x17, 0x72, 0x45, 0x38, 0x50, 0x90, 0x5a, 0x55, 0xc4, 0x1e };

uint8_t modi_test_bzip_compressed_data2[ 122 ] = {
	0x42, 0x5a, 0x68, 0x31, 0x31, 0x41, 0x59, 0x26, 0x53, 0x59, 0xef, 0x2d, 0xfa, 0x16, 0x00, 0x00,
	0x21, 0xfe, 0x57, 0xf8, 0x00, 0x00, 0xc2, 0xda, 0x00, 0x00, 0x30, 0x23, 0x30, 0x54, 0x04, 0x49,
	0x89, 0x68, 0x40, 0x05, 0x00, 0x01, 0x01, 0x00, 0x40, 0x00, 0x09, 0xa0, 0x00, 0x54, 0x61, 0xa1,
	0xa3, 0x26, 0x20, 0xc2, 0x1a, 0x06, 0x20, 0xf2, 0x83, 0x45, 0x06, 0x80, 0x1a, 0x00, 0xd1, 0xa1,
	0x90, 0xc8, 0x20, 0xe4, 0x11, 0x4d, 0x1b, 0xf8, 0x40, 0x2d, 0x15, 0x01, 0x98, 0x51, 0x82, 0x01,
	0x06, 0x0b, 0x63, 0x21, 0xd1, 0xad, 0xa9, 0xf9, 0xeb, 0x4b, 0xb3, 0xc9, 0xac, 0xf1, 0xcc, 0x68,
	0xf3, 0x2f, 0x19, 0x0a, 0x3e, 0x96, 0x3e, 0x82, 0x0a, 0x03, 0xa8, 0x0a, 0x0b, 0x35, 0x44, 0xfc,
	0x5d, 0xc9, 0x14, 0xe1, 0x42, 0x43, 0xbc, 0xb7, 0xe8, 0x58 };

uint8_t modi_test_bzip_uncompressed_data1[ 108 ] = {
	0x49, 0x66, 0x20, 0x50, 0x65, 0x74, 0x65, 0x72, 0x20, 0x50, 0x69, 0x70, 0x65, 0x72, 0x20,
	0x70, 0x69, 0x63, 0x6b, 0x65, 0x64, 0x20, 0x61, 0x20, 0x70, 0x65, 0x63, 0x6b, 0x20, 0x6f,
	0x66, 0x20, 0x70, 0x69, 0x63, 0x6b, 0x6c, 0x65, 0x64, 0x20, 0x70, 0x65, 0x70, 0x70, 0x65,
	0x72, 0x73, 0x2c, 0x20, 0x77, 0x68, 0x65, 0x72, 0x65, 0x27, 0x73, 0x20, 0x74, 0x68, 0x65,
	0x20, 0x70, 0x65, 0x63, 0x6b, 0x20, 0x6f, 0x66, 0x20, 0x70, 0x69, 0x63, 0x6b, 0x6c, 0x65,
	0x64, 0x20, 0x70, 0x65, 0x70, 0x70, 0x65, 0x72, 0x73, 0x20, 0x50, 0x65, 0x74, 0x65, 0x72,
	0x20, 0x50, 0x69, 0x70, 0x65, 0x72, 0x20, 0x70, 0x69, 0x63, 0x6b, 0x65, 0x64, 0x3f, 0x3f,
	0x3f, 0x3f, 0x3f };

uint8_t modi_test_bzip_uncompressed_data2[ 512 ] = {
	0x45, 0x46, 0x49, 0x20, 0x50, 0x41, 0x52, 0x54, 0x00, 0x00, 0x01, 0x00, 0x5c, 0x00, 0x00, 0x00,
	0x17, 0xc4, 0x17, 0x1d, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xff, 0x1f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xde, 0x1f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x87, 0x3a, 0xd6, 0x8e, 0x83, 0x17, 0xfe, 0x4a,
	0x8b, 0xa3, 0x18, 0x39, 0xc6, 0x23, 0x25, 0x86, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x80, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0xe8, 0xa8, 0x45, 0xa0, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

/* Tests the libmodi_bzip_initialize_crc32_table function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_initialize_crc32_table(
     void )
{
	/* Test invocation of function only
	 */
	libmodi_bzip_initialize_crc32_table();

	return( 1 );
}

/* Tests the libmodi_bzip_calculate_crc32 function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_calculate_crc32(
     void )
{
	char *data               = "Hello, world!";
	libcerror_error_t *error = NULL;
	uint32_t checksum        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmodi_bzip_calculate_crc32(
	          &checksum,
	          (uint8_t *) data,
	          13,
	          0,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT32(
	 "checksum",
	 checksum,
	 (uint32_t) 0x8e9a7706UL );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmodi_bzip_calculate_crc32(
	          NULL,
	          (uint8_t *) data,
	          13,
	          0,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmodi_bzip_calculate_crc32(
	          &checksum,
	          NULL,
	          13,
	          0,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmodi_bzip_calculate_crc32(
	          &checksum,
	          (uint8_t *) data,
	          (size_t) SSIZE_MAX + 1,
	          0,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libmodi_bzip_reverse_burrows_wheeler_transform function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_reverse_burrows_wheeler_transform(
     void )
{
	uint8_t expected_output_data[ 35 ] = {
		's', 'h', 'e', ' ', 's', 'e', 'l', 'l', 's', ' ', 's', 'e', 'a', 's', 'h', 'e',
	       	'l', 'l', 's', ' ', 'b', 'y', ' ', 't', 'h', 'e', ' ', 's', 'e', 'a', 's', 'h',
	       	'o', 'r', 'e' };

	uint8_t input_data[ 35 ] = {
		's', 's', 'e', 'e', 'y', 'e', 'e', ' ', 'h', 'h', 's', 's', 'h', 's', 'r', 't',
	       	's', 's', 's', 'e', 'e', 'l', 'l', 'h', 'o', 'l', 'l', ' ', ' ', ' ', 'e', 'a',
	       	'a', ' ', 'b' };

	uint8_t output_data[ 35 ];
	size_t permutations[ 35 ];

	libcerror_error_t *error  = NULL;
	void *memset_result       = NULL;
	size_t output_data_offset = 0;
	int result                = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 permutations,
	                 0,
	                 sizeof( size_t ) * 32 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test regular cases
	 */
	output_data_offset = 0;

	result = libmodi_bzip_reverse_burrows_wheeler_transform(
	          input_data,
	          35,
	          permutations,
	          30,
	          output_data,
	          35,
	          &output_data_offset,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_SIZE(
	 "output_data_offset",
	 output_data_offset,
	 (size_t) 35 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          output_data,
	          expected_output_data,
	          35 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	output_data_offset = 0;

	result = libmodi_bzip_reverse_burrows_wheeler_transform(
	          NULL,
	          35,
	          permutations,
	          30,
	          output_data,
	          35,
	          &output_data_offset,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libmodi_bzip_read_stream_header function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_read_stream_header(
     void )
{
	libcerror_error_t *error      = NULL;
	size_t compressed_data_offset = 0;
	uint8_t compression_level     = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	compressed_data_offset = 0;

	result = libmodi_bzip_read_stream_header(
	          modi_test_bzip_compressed_data1,
	          117,
	          &compressed_data_offset,
	          &compression_level,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "compression_level",
	 compression_level,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	compressed_data_offset = 0;

	result = libmodi_bzip_read_stream_header(
	          NULL,
	          117,
	          &compressed_data_offset,
	          &compression_level,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmodi_bzip_read_stream_header(
	          modi_test_bzip_compressed_data1,
	          (size_t) SSIZE_MAX + 1,
	          &compressed_data_offset,
	          &compression_level,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmodi_bzip_read_stream_header(
	          modi_test_bzip_compressed_data1,
	          117,
	          NULL,
	          &compression_level,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmodi_bzip_read_stream_header(
	          modi_test_bzip_compressed_data1,
	          117,
	          &compressed_data_offset,
	          NULL,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libmodi_bzip_read_signature function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_read_signature(
     void )
{
	libcerror_error_t *error         = NULL;
	libmodi_bit_stream_t *bit_stream = NULL;
	uint64_t signature               = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libmodi_bit_stream_initialize(
	          &bit_stream,
	          modi_test_bzip_compressed_data1,
	          117,
	          4,
	          LIBMODI_BIT_STREAM_STORAGE_TYPE_BYTE_FRONT_TO_BACK,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libmodi_bzip_read_signature(
	          bit_stream,
	          &signature,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "signature",
	 signature,
	 (uint64_t) 0x314159265359UL );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmodi_bzip_read_signature(
	          NULL,
	          &signature,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmodi_bit_stream_free(
	          &bit_stream,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( bit_stream != NULL )
	{
		libmodi_bit_stream_free(
		 &bit_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_bzip_read_block_header function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_read_block_header(
     void )
{
	libcerror_error_t *error         = NULL;
	libmodi_bit_stream_t *bit_stream = NULL;
	uint64_t signature               = 0;
	uint32_t origin_pointer          = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libmodi_bit_stream_initialize(
	          &bit_stream,
	          modi_test_bzip_compressed_data1,
	          117,
	          4,
	          LIBMODI_BIT_STREAM_STORAGE_TYPE_BYTE_FRONT_TO_BACK,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_signature(
	          bit_stream,
	          &signature,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "signature",
	 signature,
	 (uint64_t) 0x314159265359UL );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libmodi_bzip_read_block_header(
	          bit_stream,
	          signature,
	          &origin_pointer,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT32(
	 "origin_pointer",
	 origin_pointer,
	 (uint32_t) 24 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmodi_bzip_read_block_header(
	          NULL,
	          signature,
	          &origin_pointer,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmodi_bit_stream_free(
	          &bit_stream,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( bit_stream != NULL )
	{
		libmodi_bit_stream_free(
		 &bit_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_bzip_read_symbol_stack function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_read_symbol_stack(
     void )
{
	uint8_t symbol_stack[ 256 ];

	uint8_t expected_symbol_stack[ 22 ] = {
		1, 32, 39, 44, 63, 73, 80, 97, 99, 100, 101, 102, 104, 105, 107, 108,
	       	111, 112, 114, 115, 116, 119 };

	libcerror_error_t *error            = NULL;
	libmodi_bit_stream_t *bit_stream    = NULL;
	void *memset_result                 = NULL;
	uint64_t signature                  = 0;
	uint32_t origin_pointer             = 0;
	uint16_t number_of_symbols          = 0;
	int result                          = 0;

	/* Initialize test
	 */
	result = libmodi_bit_stream_initialize(
	          &bit_stream,
	          modi_test_bzip_compressed_data1,
	          117,
	          4,
	          LIBMODI_BIT_STREAM_STORAGE_TYPE_BYTE_FRONT_TO_BACK,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_signature(
	          bit_stream,
	          &signature,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "signature",
	 signature,
	 (uint64_t) 0x314159265359UL );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_block_header(
	          bit_stream,
	          signature,
	          &origin_pointer,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT32(
	 "origin_pointer",
	 origin_pointer,
	 (uint32_t) 24 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memset_result = memory_set(
	                 symbol_stack,
	                 0,
	                 256 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test regular cases
	 */
	result = libmodi_bzip_read_symbol_stack(
	          bit_stream,
	          symbol_stack,
	          &number_of_symbols,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT16(
	 "number_of_symbols",
	 number_of_symbols,
	 (uint16_t) 24 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          symbol_stack,
	          expected_symbol_stack,
	          22 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmodi_bzip_read_symbol_stack(
	          NULL,
	          symbol_stack,
	          &number_of_symbols,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmodi_bit_stream_free(
	          &bit_stream,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( bit_stream != NULL )
	{
		libmodi_bit_stream_free(
		 &bit_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_bzip_read_selectors function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_read_selectors(
     void )
{
	uint8_t symbol_stack[ 256 ];
	uint8_t selectors[ ( 1 << 15 ) + 1 ];

	uint8_t expected_selectors[ 2 ]  = {
		0, 1 };

	libcerror_error_t *error         = NULL;
	libmodi_bit_stream_t *bit_stream = NULL;
	void *memset_result              = NULL;
	uint64_t signature               = 0;
	uint32_t origin_pointer          = 0;
	uint32_t value_32bit             = 0;
	uint16_t number_of_selectors     = 0;
	uint16_t number_of_symbols       = 0;
	uint8_t number_of_trees          = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libmodi_bit_stream_initialize(
	          &bit_stream,
	          modi_test_bzip_compressed_data1,
	          117,
	          4,
	          LIBMODI_BIT_STREAM_STORAGE_TYPE_BYTE_FRONT_TO_BACK,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_signature(
	          bit_stream,
	          &signature,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "signature",
	 signature,
	 (uint64_t) 0x314159265359UL );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_block_header(
	          bit_stream,
	          signature,
	          &origin_pointer,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT32(
	 "origin_pointer",
	 origin_pointer,
	 (uint32_t) 24 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memset_result = memory_set(
	                 symbol_stack,
	                 0,
	                 256 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmodi_bzip_read_symbol_stack(
	          bit_stream,
	          symbol_stack,
	          &number_of_symbols,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT16(
	 "number_of_symbols",
	 number_of_symbols,
	 (uint16_t) 24 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bit_stream_get_value(
	          bit_stream,
	          18,
	          &value_32bit,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_selectors = (uint16_t) ( value_32bit & 0x00007fffUL );
	value_32bit       >>= 15;
	number_of_trees     = (uint8_t) ( value_32bit & 0x00000007UL );

	MODI_TEST_ASSERT_EQUAL_UINT16(
	 "number_of_selectors",
	 number_of_selectors,
	 (uint16_t) 2 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "number_of_trees",
	 number_of_trees,
	 (uint8_t) 2 );

	/* Test regular cases
	 */
	result = libmodi_bzip_read_selectors(
	          bit_stream,
	          selectors,
	          number_of_selectors,
	          number_of_trees,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          selectors,
	          expected_selectors,
	          2 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmodi_bzip_read_selectors(
	          NULL,
	          selectors,
	          number_of_selectors,
	          number_of_trees,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmodi_bit_stream_free(
	          &bit_stream,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( bit_stream != NULL )
	{
		libmodi_bit_stream_free(
		 &bit_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_bzip_read_huffman_tree function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_read_huffman_tree(
     void )
{
	uint8_t symbol_stack[ 256 ];
	uint8_t selectors[ ( 1 << 15 ) + 1 ];

	libcerror_error_t *error             = NULL;
	libmodi_bit_stream_t *bit_stream     = NULL;
	libmodi_huffman_tree_t *huffman_tree = NULL;
	void *memset_result                  = NULL;
	uint64_t signature                   = 0;
	uint32_t origin_pointer              = 0;
	uint32_t value_32bit                 = 0;
	uint16_t number_of_selectors         = 0;
	uint16_t number_of_symbols           = 0;
	uint8_t number_of_trees              = 0;
	int result                           = 0;

	/* Initialize test
	 */
	result = libmodi_bit_stream_initialize(
	          &bit_stream,
	          modi_test_bzip_compressed_data1,
	          117,
	          4,
	          LIBMODI_BIT_STREAM_STORAGE_TYPE_BYTE_FRONT_TO_BACK,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_signature(
	          bit_stream,
	          &signature,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "signature",
	 signature,
	 (uint64_t) 0x314159265359UL );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_block_header(
	          bit_stream,
	          signature,
	          &origin_pointer,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT32(
	 "origin_pointer",
	 origin_pointer,
	 (uint32_t) 24 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memset_result = memory_set(
	                 symbol_stack,
	                 0,
	                 256 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmodi_bzip_read_symbol_stack(
	          bit_stream,
	          symbol_stack,
	          &number_of_symbols,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT16(
	 "number_of_symbols",
	 number_of_symbols,
	 (uint16_t) 24 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bit_stream_get_value(
	          bit_stream,
	          18,
	          &value_32bit,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_selectors = (uint16_t) ( value_32bit & 0x00007fffUL );
	value_32bit       >>= 15;
	number_of_trees     = (uint8_t) ( value_32bit & 0x00000007UL );

	MODI_TEST_ASSERT_EQUAL_UINT16(
	 "number_of_selectors",
	 number_of_selectors,
	 (uint16_t) 2 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "number_of_trees",
	 number_of_trees,
	 (uint8_t) 2 );

	result = libmodi_bzip_read_selectors(
	          bit_stream,
	          selectors,
	          number_of_selectors,
	          number_of_trees,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_huffman_tree_initialize(
	          &huffman_tree,
	          number_of_symbols,
	          20,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "huffman_tree",
	 huffman_tree );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libmodi_bzip_read_huffman_tree(
	          bit_stream,
	          huffman_tree,
	          number_of_symbols,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmodi_bzip_read_huffman_tree(
	          NULL,
	          huffman_tree,
	          number_of_symbols,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmodi_huffman_tree_free(
	          &huffman_tree,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "huffman_tree",
	 huffman_tree );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bit_stream_free(
	          &bit_stream,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( huffman_tree != NULL )
	{
		libmodi_huffman_tree_free(
		 &huffman_tree,
		 NULL );
	}
	if( bit_stream != NULL )
	{
		libmodi_bit_stream_free(
		 &bit_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_bzip_read_huffman_trees function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_read_huffman_trees(
     void )
{
	uint8_t symbol_stack[ 256 ];
	uint8_t selectors[ ( 1 << 15 ) + 1 ];

	libmodi_huffman_tree_t *huffman_trees[ 7 ] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL };
	libcerror_error_t *error                   = NULL;
	libmodi_bit_stream_t *bit_stream           = NULL;
	void *memset_result                        = NULL;
	uint64_t signature                         = 0;
	uint32_t origin_pointer                    = 0;
	uint32_t value_32bit                       = 0;
	uint16_t number_of_selectors               = 0;
	uint16_t number_of_symbols                 = 0;
	uint8_t number_of_trees                    = 0;
	uint8_t tree_index                         = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libmodi_bit_stream_initialize(
	          &bit_stream,
	          modi_test_bzip_compressed_data1,
	          117,
	          4,
	          LIBMODI_BIT_STREAM_STORAGE_TYPE_BYTE_FRONT_TO_BACK,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_signature(
	          bit_stream,
	          &signature,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "signature",
	 signature,
	 (uint64_t) 0x314159265359UL );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_block_header(
	          bit_stream,
	          signature,
	          &origin_pointer,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT32(
	 "origin_pointer",
	 origin_pointer,
	 (uint32_t) 24 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memset_result = memory_set(
	                 symbol_stack,
	                 0,
	                 256 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmodi_bzip_read_symbol_stack(
	          bit_stream,
	          symbol_stack,
	          &number_of_symbols,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT16(
	 "number_of_symbols",
	 number_of_symbols,
	 (uint16_t) 24 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bit_stream_get_value(
	          bit_stream,
	          18,
	          &value_32bit,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_selectors = (uint16_t) ( value_32bit & 0x00007fffUL );
	value_32bit       >>= 15;
	number_of_trees     = (uint8_t) ( value_32bit & 0x00000007UL );

	MODI_TEST_ASSERT_EQUAL_UINT16(
	 "number_of_selectors",
	 number_of_selectors,
	 (uint16_t) 2 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "number_of_trees",
	 number_of_trees,
	 (uint8_t) 2 );

	result = libmodi_bzip_read_selectors(
	          bit_stream,
	          selectors,
	          number_of_selectors,
	          number_of_trees,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libmodi_bzip_read_huffman_trees(
	          bit_stream,
	          huffman_trees,
	          number_of_trees,
	          number_of_symbols,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmodi_bzip_read_huffman_trees(
	          NULL,
	          huffman_trees,
	          number_of_trees,
	          number_of_symbols,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	for( tree_index = 0;
	     tree_index < number_of_trees;
	     tree_index++ )
	{
		result = libmodi_huffman_tree_free(
		          &( huffman_trees[ tree_index ] ),
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "huffman_tree",
		 huffman_trees[ tree_index ] );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libmodi_bit_stream_free(
	          &bit_stream,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	for( tree_index = 0;
	     tree_index < number_of_trees;
	     tree_index++ )
	{
		libmodi_huffman_tree_free(
		 &( huffman_trees[ tree_index ] ),
		 NULL );
	}
	if( bit_stream != NULL )
	{
		libmodi_bit_stream_free(
		 &bit_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_bzip_read_block_data function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_read_block_data(
     void )
{
	uint8_t block_data[ 128 ];
	uint8_t symbol_stack[ 256 ];
	uint8_t selectors[ ( 1 << 15 ) + 1 ];

	uint8_t expected_block_data[ 108 ] = {
		0x3f, 0x66, 0x73, 0x72, 0x72, 0x64, 0x6b, 0x6b, 0x65, 0x61, 0x64, 0x64, 0x72, 0x72, 0x66, 0x66,
		0x73, 0x2c, 0x65, 0x73, 0x3f, 0x3f, 0x3f, 0x64, 0x01, 0x20, 0x20, 0x20, 0x20, 0x20, 0x65, 0x65,
		0x69, 0x69, 0x69, 0x69, 0x65, 0x65, 0x65, 0x65, 0x68, 0x72, 0x70, 0x70, 0x6b, 0x6c, 0x6c, 0x6b,
		0x70, 0x70, 0x74, 0x74, 0x70, 0x70, 0x68, 0x70, 0x70, 0x50, 0x50, 0x49, 0x6f, 0x6f, 0x74, 0x77,
		0x70, 0x70, 0x70, 0x70, 0x50, 0x50, 0x63, 0x63, 0x63, 0x63, 0x63, 0x63, 0x6b, 0x6b, 0x20, 0x20,
		0x20, 0x20, 0x20, 0x20, 0x69, 0x69, 0x70, 0x70, 0x20, 0x20, 0x20, 0x20, 0x65, 0x65, 0x65, 0x65,
		0x65, 0x65, 0x65, 0x65, 0x65, 0x72, 0x27, 0x72, 0x65, 0x65, 0x20, 0x20 };

	libmodi_huffman_tree_t *huffman_trees[ 7 ] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL };
	libcerror_error_t *error                   = NULL;
	libmodi_bit_stream_t *bit_stream           = NULL;
	void *memset_result                        = NULL;
	size_t block_data_size                     = 0;
	uint64_t signature                         = 0;
	uint32_t origin_pointer                    = 0;
	uint32_t value_32bit                       = 0;
	uint16_t number_of_selectors               = 0;
	uint16_t number_of_symbols                 = 0;
	uint8_t number_of_trees                    = 0;
	uint8_t tree_index                         = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libmodi_bit_stream_initialize(
	          &bit_stream,
	          modi_test_bzip_compressed_data1,
	          117,
	          4,
	          LIBMODI_BIT_STREAM_STORAGE_TYPE_BYTE_FRONT_TO_BACK,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_signature(
	          bit_stream,
	          &signature,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "signature",
	 signature,
	 (uint64_t) 0x314159265359UL );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_block_header(
	          bit_stream,
	          signature,
	          &origin_pointer,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT32(
	 "origin_pointer",
	 origin_pointer,
	 (uint32_t) 24 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memset_result = memory_set(
	                 symbol_stack,
	                 0,
	                 256 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmodi_bzip_read_symbol_stack(
	          bit_stream,
	          symbol_stack,
	          &number_of_symbols,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT16(
	 "number_of_symbols",
	 number_of_symbols,
	 (uint16_t) 24 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bit_stream_get_value(
	          bit_stream,
	          18,
	          &value_32bit,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_selectors = (uint16_t) ( value_32bit & 0x00007fffUL );
	value_32bit       >>= 15;
	number_of_trees     = (uint8_t) ( value_32bit & 0x00000007UL );

	MODI_TEST_ASSERT_EQUAL_UINT16(
	 "number_of_selectors",
	 number_of_selectors,
	 (uint16_t) 2 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "number_of_trees",
	 number_of_trees,
	 (uint8_t) 2 );

	result = libmodi_bzip_read_selectors(
	          bit_stream,
	          selectors,
	          number_of_selectors,
	          number_of_trees,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_huffman_trees(
	          bit_stream,
	          huffman_trees,
	          number_of_trees,
	          number_of_symbols,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	block_data_size = 128;

	result = libmodi_bzip_read_block_data(
	          bit_stream,
	          huffman_trees,
	          number_of_trees,
	          selectors,
	          number_of_selectors,
	          symbol_stack,
	          number_of_symbols,
	          block_data,
	          &block_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_SIZE(
	 "block_data_size",
	 block_data_size,
	 (size_t) 108 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          block_data,
	          expected_block_data,
	          108 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmodi_bzip_read_block_data(
	          NULL,
	          huffman_trees,
	          number_of_trees,
	          selectors,
	          number_of_selectors,
	          symbol_stack,
	          number_of_symbols,
	          block_data,
	          &block_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	for( tree_index = 0;
	     tree_index < number_of_trees;
	     tree_index++ )
	{
		result = libmodi_huffman_tree_free(
		          &( huffman_trees[ tree_index ] ),
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "huffman_tree",
		 huffman_trees[ tree_index ] );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libmodi_bit_stream_free(
	          &bit_stream,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	for( tree_index = 0;
	     tree_index < number_of_trees;
	     tree_index++ )
	{
		libmodi_huffman_tree_free(
		 &( huffman_trees[ tree_index ] ),
		 NULL );
	}
	if( bit_stream != NULL )
	{
		libmodi_bit_stream_free(
		 &bit_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_bzip_read_stream_footer function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_read_stream_footer(
     void )
{
	libcerror_error_t *error         = NULL;
	libmodi_bit_stream_t *bit_stream = NULL;
	uint64_t signature               = 0;
	uint32_t checksum                = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libmodi_bit_stream_initialize(
	          &bit_stream,
	          modi_test_bzip_compressed_data1,
	          117,
	          107,
	          LIBMODI_BIT_STREAM_STORAGE_TYPE_BYTE_FRONT_TO_BACK,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_bzip_read_signature(
	          bit_stream,
	          &signature,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "signature",
	 signature,
	 (uint64_t) 0x177245385090UL );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libmodi_bzip_read_stream_footer(
	          bit_stream,
	          signature,
	          &checksum,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT32(
	 "checksum",
	 checksum,
	 (uint32_t) 0x5a55c41eUL );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmodi_bzip_read_stream_footer(
	          NULL,
	          signature,
	          &checksum,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmodi_bit_stream_free(
	          &bit_stream,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "bit_stream",
	 bit_stream );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( bit_stream != NULL )
	{
		libmodi_bit_stream_free(
		 &bit_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_bzip_decompress function
 * Returns 1 if successful or 0 if not
 */
int modi_test_bzip_decompress(
     void )
{
	uint8_t corrupted_data[ 128 ];
	uint8_t uncompressed_data[ 512 ];

	libcerror_error_t *error        = NULL;
	void *memcpy_result             = NULL;
	size_t truncated_size           = 0;
	size_t uncompressed_data_size   = 0;
	int result                      = 0;

#if defined( HAVE_MODI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 16;
	int number_of_memset_fail_tests = 6;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	uncompressed_data_size = 512;

	result = libmodi_bzip_decompress(
	          modi_test_bzip_compressed_data1,
	          117,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 108 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          modi_test_bzip_uncompressed_data1,
	          108 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	uncompressed_data_size = 512;

	result = libmodi_bzip_decompress(
	          modi_test_bzip_compressed_data2,
	          122,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 512 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          modi_test_bzip_uncompressed_data2,
	          512 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test uncompressed data too small
	 */
	uncompressed_data_size = 10;

	result = libmodi_bzip_decompress(
	          modi_test_bzip_compressed_data1,
	          117,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases
	 */
	uncompressed_data_size = 512;

	result = libmodi_bzip_decompress(
	          NULL,
	          117,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmodi_bzip_decompress(
	          modi_test_bzip_compressed_data1,
	          10,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmodi_bzip_decompress(
	          modi_test_bzip_compressed_data1,
	          (size_t) SSIZE_MAX + 1,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmodi_bzip_decompress(
	          modi_test_bzip_compressed_data1,
	          117,
	          NULL,
	          &uncompressed_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmodi_bzip_decompress(
	          modi_test_bzip_compressed_data1,
	          117,
	          uncompressed_data,
	          NULL,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test invalid stream header
	 */
	memcpy_result = memory_copy(
	                 corrupted_data,
	                 modi_test_bzip_compressed_data1,
	                 117 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	corrupted_data[ 0 ] = 'X';
	uncompressed_data_size = 512;

	result = libmodi_bzip_decompress(
	          corrupted_data,
	          117,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test unsupported block signature
	 */
	corrupted_data[ 0 ] = 'B';
	corrupted_data[ 4 ] = 0xff;
	uncompressed_data_size = 512;

	result = libmodi_bzip_decompress(
	          corrupted_data,
	          117,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test randomized flag set in block header
	 */
	memcpy_result = memory_copy(
	                 corrupted_data,
	                 modi_test_bzip_compressed_data1,
	                 117 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	corrupted_data[ 14 ] |= 0x80;
	uncompressed_data_size = 512;

	result = libmodi_bzip_decompress(
	          corrupted_data,
	          117,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test out-of-bounds origin pointer
	 */
	memcpy_result = memory_copy(
	                 corrupted_data,
	                 modi_test_bzip_compressed_data1,
	                 117 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	corrupted_data[ 14 ] = 0x7f;
	corrupted_data[ 15 ] = 0xff;
	corrupted_data[ 16 ] = 0xff;
	uncompressed_data_size = 512;

	result = libmodi_bzip_decompress(
	          corrupted_data,
	          117,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test checksum mismatch
	 */
	memcpy_result = memory_copy(
	                 corrupted_data,
	                 modi_test_bzip_compressed_data1,
	                 117 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	corrupted_data[ 115 ] ^= 0xff;
	uncompressed_data_size = 512;

	result = libmodi_bzip_decompress(
	          corrupted_data,
	          117,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test truncated streams across every boundary
	 */
	for( truncated_size = 14;
	     truncated_size < 115;
	     truncated_size++ )
	{
		uncompressed_data_size = 512;

		result = libmodi_bzip_decompress(
		          modi_test_bzip_compressed_data1,
		          truncated_size,
		          uncompressed_data,
		          &uncompressed_data_size,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_MODI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		uncompressed_data_size = 512;

		modi_test_malloc_attempts_before_fail = test_number;

		result = libmodi_bzip_decompress(
		          modi_test_bzip_compressed_data1,
		          117,
		          uncompressed_data,
		          &uncompressed_data_size,
		          &error );

		if( modi_test_malloc_attempts_before_fail != -1 )
		{
			modi_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MODI_TEST_ASSERT_IS_NOT_NULL(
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
		uncompressed_data_size = 512;

		modi_test_memset_attempts_before_fail = test_number;

		result = libmodi_bzip_decompress(
		          modi_test_bzip_compressed_data1,
		          117,
		          uncompressed_data,
		          &uncompressed_data_size,
		          &error );

		if( modi_test_memset_attempts_before_fail != -1 )
		{
			modi_test_memset_attempts_before_fail = -1;
		}
		else
		{
			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MODI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_MODI_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc MODI_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] MODI_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc MODI_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] MODI_TEST_ATTRIBUTE_UNUSED )
#endif
{
	MODI_TEST_UNREFERENCED_PARAMETER( argc )
	MODI_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_DEBUG_OUTPUT ) && defined( MODI_TEST_BZIP_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

	MODI_TEST_RUN(
	 "libmodi_bzip_initialize_crc32_table",
	 modi_test_bzip_initialize_crc32_table );

	MODI_TEST_RUN(
	 "libmodi_bzip_calculate_crc32",
	 modi_test_bzip_calculate_crc32 );

	MODI_TEST_RUN(
	 "libmodi_bzip_reverse_burrows_wheeler_transform",
	 modi_test_bzip_reverse_burrows_wheeler_transform );

	MODI_TEST_RUN(
	 "libmodi_bzip_read_stream_header",
	 modi_test_bzip_read_stream_header );

	MODI_TEST_RUN(
	 "libmodi_bzip_read_signature",
	 modi_test_bzip_read_signature );

	MODI_TEST_RUN(
	 "libmodi_bzip_read_block_header",
	 modi_test_bzip_read_block_header );

	MODI_TEST_RUN(
	 "libmodi_bzip_read_symbol_stack",
	 modi_test_bzip_read_symbol_stack );

	MODI_TEST_RUN(
	 "libmodi_bzip_read_selectors",
	 modi_test_bzip_read_selectors );

	MODI_TEST_RUN(
	 "libmodi_bzip_read_huffman_tree",
	 modi_test_bzip_read_huffman_tree );

	MODI_TEST_RUN(
	 "libmodi_bzip_read_huffman_trees",
	 modi_test_bzip_read_huffman_trees );

	MODI_TEST_RUN(
	 "libmodi_bzip_read_block_data",
	 modi_test_bzip_read_block_data );

	MODI_TEST_RUN(
	 "libmodi_bzip_read_stream_footer",
	 modi_test_bzip_read_stream_footer );

	MODI_TEST_RUN(
	 "libmodi_bzip_decompress",
	 modi_test_bzip_decompress );

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */
}

