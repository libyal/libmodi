/*
 * Library compression functions test program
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
#include "modi_test_libmodi.h"
#include "modi_test_macros.h"
#include "modi_test_unused.h"

#include "../libmodi/libmodi_compression.h"
#include "../libmodi/libmodi_definitions.h"

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

/* ADC compressed "Hello, world!" (literal chunk of 13 bytes: 0x80 | 12 = 0x8c)
 */
uint8_t modi_test_compression_adc_data[ 14 ] = {
	0x8c, 'H', 'e', 'l', 'l', 'o', ',', ' ', 'w', 'o', 'r', 'l', 'd', '!' };

/* BZIP2 compressed "If Peter Piper picked a peck of pickled peppers, where's the peck of pickled peppers Peter Piper picked?????"
 */
uint8_t modi_test_compression_bzip2_data[ 117 ] = {
	0x42, 0x5a, 0x68, 0x31, 0x31, 0x41, 0x59, 0x26, 0x53, 0x59, 0x5a, 0x55, 0xc4, 0x1e, 0x00, 0x00,
	0x0c, 0x5f, 0x80, 0x20, 0x00, 0x40, 0x84, 0x00, 0x00, 0x80, 0x20, 0x40, 0x00, 0x2f, 0x6c, 0xdc,
	0x80, 0x20, 0x00, 0x48, 0x4a, 0x9a, 0x4c, 0xd5, 0x53, 0xfc, 0x69, 0xa5, 0x53, 0xff, 0x55, 0x3f,
	0x69, 0x50, 0x15, 0x48, 0x95, 0x4f, 0xff, 0x55, 0x51, 0xff, 0xaa, 0xa0, 0xff, 0xf5, 0x55, 0x31,
	0xff, 0xaa, 0xa7, 0xfb, 0x4b, 0x34, 0xc9, 0xb8, 0x38, 0xff, 0x16, 0x14, 0x56, 0x5a, 0xe2, 0x8b,
	0x9d, 0x50, 0xb9, 0x00, 0x81, 0x1a, 0x91, 0xfa, 0x25, 0x4f, 0x08, 0x5f, 0x4b, 0x5f, 0x53, 0x92,
	0x4b, 0x11, 0xc5, 0x22, 0x92, 0xd9, 0x50, 0x56, 0x6b, 0x6f, 0x9e, 0x17, 0x72, 0x45, 0x38, 0x50,
	0x90, 0x5a, 0x55, 0xc4, 0x1e };

/* zlib/DEFLATE compressed "Hello, world!"
 */
uint8_t modi_test_compression_deflate_data[ 21 ] = {
	0x78, 0x9c, 0xf3, 0x48, 0xcd, 0xc9, 0xc9, 0xd7, 0x51, 0x28, 0xcf, 0x2f, 0xca, 0x49, 0x51, 0x04,
	0x00, 0x20, 0x5e, 0x04, 0x8a };

/* LZFSE uncompressed block ('bvx-' + 4-byte LE size 13 + "Hello, world!" + 'bvx$')
 */
uint8_t modi_test_compression_lzfse_data[ 25 ] = {
	'b', 'v', 'x', '-', 0x0d, 0x00, 0x00, 0x00, 'H', 'e', 'l', 'l', 'o', ',', ' ', 'w',
	'o', 'r', 'l', 'd', '!', 'b', 'v', 'x', '$' };

/* XZ/LZMA compressed "Hello, world!"
 */
uint8_t modi_test_compression_lzma_data[ 72 ] = {
	0xfd, 0x37, 0x7a, 0x58, 0x5a, 0x00, 0x00, 0x04, 0xe6, 0xd6, 0xb4, 0x46, 0x02, 0x00, 0x21, 0x01,
	0x16, 0x00, 0x00, 0x00, 0x74, 0x2f, 0xe5, 0xa3, 0x01, 0x00, 0x0c, 0x48, 0x65, 0x6c, 0x6c, 0x6f,
	0x2c, 0x20, 0x77, 0x6f, 0x72, 0x6c, 0x64, 0x21, 0x00, 0x00, 0x00, 0x00, 0xc4, 0x77, 0x58, 0x66,
	0x43, 0xe1, 0x59, 0x8e, 0x00, 0x01, 0x25, 0x0d, 0x71, 0x19, 0xc4, 0xb6, 0x1f, 0xb6, 0xf3, 0x7d,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x04, 0x59, 0x5a };

uint8_t modi_test_compression_invalid_data[ 8 ] = {
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };

/* Tests the libmodi_decompress_data function
 * Returns 1 if successful or 0 if not
 */
int modi_test_compression_decompress_data(
     void )
{
	uint8_t uncompressed_data[ 256 ];

	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

	/* Test ADC decompression
	 */
	uncompressed_data_size = 256;

	result = libmodi_decompress_data(
	          modi_test_compression_adc_data,
	          sizeof( modi_test_compression_adc_data ),
	          LIBMODI_COMPRESSION_METHOD_ADC,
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
	 (size_t) 13 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          "Hello, world!",
	          13 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test BZIP2 decompression
	 */
	uncompressed_data_size = 256;

	result = libmodi_decompress_data(
	          modi_test_compression_bzip2_data,
	          sizeof( modi_test_compression_bzip2_data ),
	          LIBMODI_COMPRESSION_METHOD_BZIP2,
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
	          "If Peter Piper picked",
	          21 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test DEFLATE decompression
	 */
	uncompressed_data_size = 256;

	result = libmodi_decompress_data(
	          modi_test_compression_deflate_data,
	          sizeof( modi_test_compression_deflate_data ),
	          LIBMODI_COMPRESSION_METHOD_DEFLATE,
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
	 (size_t) 13 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          "Hello, world!",
	          13 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test LZFSE decompression
	 */
	uncompressed_data_size = 256;

	result = libmodi_decompress_data(
	          modi_test_compression_lzfse_data,
	          sizeof( modi_test_compression_lzfse_data ),
	          LIBMODI_COMPRESSION_METHOD_LZFSE,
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
	 (size_t) 13 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          "Hello, world!",
	          13 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test LZMA decompression
	 */
	uncompressed_data_size = 256;

	result = libmodi_decompress_data(
	          modi_test_compression_lzma_data,
	          sizeof( modi_test_compression_lzma_data ),
	          LIBMODI_COMPRESSION_METHOD_LZMA,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

#if defined( HAVE_LIBLZMA ) || defined( LIBLZMA_DLL )
	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 13 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          "Hello, world!",
	          13 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
#else
	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_LIBLZMA ) || defined( LIBLZMA_DLL ) */

	/* Test error cases: invalid arguments
	 */
	uncompressed_data_size = 256;

	result = libmodi_decompress_data(
	          NULL,
	          sizeof( modi_test_compression_deflate_data ),
	          LIBMODI_COMPRESSION_METHOD_DEFLATE,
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

	result = libmodi_decompress_data(
	          modi_test_compression_deflate_data,
	          sizeof( modi_test_compression_deflate_data ),
	          LIBMODI_COMPRESSION_METHOD_DEFLATE,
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

	result = libmodi_decompress_data(
	          uncompressed_data,
	          16,
	          LIBMODI_COMPRESSION_METHOD_DEFLATE,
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

	result = libmodi_decompress_data(
	          modi_test_compression_deflate_data,
	          sizeof( modi_test_compression_deflate_data ),
	          LIBMODI_COMPRESSION_METHOD_DEFLATE,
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

	/* Test unsupported compression method
	 */
	uncompressed_data_size = 256;

	result = libmodi_decompress_data(
	          modi_test_compression_deflate_data,
	          sizeof( modi_test_compression_deflate_data ),
	          -1,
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

	/* Test corrupt data and target buffer too small for each method
	 */
	uncompressed_data_size = 256;

	result = libmodi_decompress_data(
	          modi_test_compression_invalid_data,
	          sizeof( modi_test_compression_invalid_data ),
	          LIBMODI_COMPRESSION_METHOD_ADC,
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

	uncompressed_data_size = 256;

	result = libmodi_decompress_data(
	          modi_test_compression_invalid_data,
	          sizeof( modi_test_compression_invalid_data ),
	          LIBMODI_COMPRESSION_METHOD_BZIP2,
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

	uncompressed_data_size = 4;

	result = libmodi_decompress_data(
	          modi_test_compression_bzip2_data,
	          sizeof( modi_test_compression_bzip2_data ),
	          LIBMODI_COMPRESSION_METHOD_BZIP2,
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

	uncompressed_data_size = 256;

	result = libmodi_decompress_data(
	          modi_test_compression_invalid_data,
	          sizeof( modi_test_compression_invalid_data ),
	          LIBMODI_COMPRESSION_METHOD_DEFLATE,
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

	uncompressed_data_size = 4;

	result = libmodi_decompress_data(
	          modi_test_compression_deflate_data,
	          sizeof( modi_test_compression_deflate_data ),
	          LIBMODI_COMPRESSION_METHOD_DEFLATE,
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

	uncompressed_data_size = 256;

	result = libmodi_decompress_data(
	          modi_test_compression_invalid_data,
	          sizeof( modi_test_compression_invalid_data ),
	          LIBMODI_COMPRESSION_METHOD_LZFSE,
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

#if defined( HAVE_LIBLZMA ) || defined( LIBLZMA_DLL )
	uncompressed_data_size = 256;

	result = libmodi_decompress_data(
	          modi_test_compression_invalid_data,
	          sizeof( modi_test_compression_invalid_data ),
	          LIBMODI_COMPRESSION_METHOD_LZMA,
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

	uncompressed_data_size = 4;

	result = libmodi_decompress_data(
	          modi_test_compression_lzma_data,
	          sizeof( modi_test_compression_lzma_data ),
	          LIBMODI_COMPRESSION_METHOD_LZMA,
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
#endif /* defined( HAVE_LIBLZMA ) || defined( LIBLZMA_DLL ) */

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

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

	MODI_TEST_RUN(
	 "libmodi_decompress_data",
	 modi_test_compression_decompress_data );

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */
}
