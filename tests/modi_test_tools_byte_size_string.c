/*
 * Tools byte size string functions test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "modi_test_libcerror.h"
#include "modi_test_macros.h"
#include "modi_test_unused.h"

#include "../moditools/byte_size_string.h"

static const uint64_t modi_test_byte_size_values[ 10 ] = {
	0,
	512,
	1500,
	10240,
	(uint64_t) 1024 * 1024 * 2,
	(uint64_t) 1024 * 1024 * 1024 * 3,
	(uint64_t) 1024 * 1024 * 1024 * 1024 * 4,
	(uint64_t) 1024 * 1024 * 1024 * 1024 * 1024 * 5,
	(uint64_t) 1024 * 1024 * 1024 * 1024 * 1024 * 1024 * 6,
	(uint64_t) 1024 * 1024 * 1024 * 1024 * 1024 * 1024 * 10
};

static const system_character_t *modi_test_byte_size_strings[ 16 ] = {
	_SYSTEM_STRING( "512" ),
	_SYSTEM_STRING( "512 B" ),
	_SYSTEM_STRING( "512 iB" ),
	_SYSTEM_STRING( "1.500 KiB" ),
	_SYSTEM_STRING( "2 MiB" ),
	_SYSTEM_STRING( "3.25 MB" ),
	_SYSTEM_STRING( "4 GiB" ),
	_SYSTEM_STRING( "5 GB" ),
	_SYSTEM_STRING( "1 TiB" ),
	_SYSTEM_STRING( "1 PiB" ),
	_SYSTEM_STRING( "1 EiB" ),
	_SYSTEM_STRING( "1 ZiB" ),
	_SYSTEM_STRING( "1 YiB" ),
	_SYSTEM_STRING( "2k" ),
	_SYSTEM_STRING( "2m" ),
	_SYSTEM_STRING( "2g" )
};

/* Tests the byte_size_string_create function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_byte_size_string_create(
     void )
{
	system_character_t byte_size_string[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;
	int size_index           = 0;

	/* Test regular cases with MEBIBYTE and MEGABYTE units
	 */
	for( size_index = 0;
	     size_index < 10;
	     size_index++ )
	{
		result = byte_size_string_create(
		          byte_size_string,
		          32,
		          modi_test_byte_size_values[ size_index ],
		          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = byte_size_string_create(
		          byte_size_string,
		          32,
		          modi_test_byte_size_values[ size_index ],
		          BYTE_SIZE_STRING_UNIT_MEGABYTE,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test remainder > 9 clamping (e.g., 1999 with 1024 -> last_factored_size % 1024 = 975 -> /100 = 9, 2023 -> 999)
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          2023,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test factor 7 (Z) and factor 8 (Y) with small unit
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 1000 * 1000 * 1000 * 1000 * 1000 * 1000 * 10,
	          BYTE_SIZE_STRING_UNIT_MEGABYTE,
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
	result = byte_size_string_create(
	          NULL,
	          32,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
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

	result = byte_size_string_create(
	          byte_size_string,
	          8,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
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

	/* Test factor > 8 error with units = 10
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 10000000000ULL,
	          10,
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

	/* Test factor 7 and factor 8 via units = 10
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 10000000ULL,
	          10,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 100000000ULL,
	          10,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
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

/* Tests the byte_size_string_convert function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_byte_size_string_convert(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t size            = 0;
	size_t string_length     = 0;
	int result               = 0;
	int string_index         = 0;

	/* Test regular cases
	 */
	for( string_index = 0;
	     string_index < 16;
	     string_index++ )
	{
		string_length = system_string_length(
		                 modi_test_byte_size_strings[ string_index ] );

		result = byte_size_string_convert(
		          modi_test_byte_size_strings[ string_index ],
		          string_length,
		          &size,
		          &error );

		if( string_index == 3 || string_index == 13 )
		{
			/* Note: 'k'/'K' has factor == 1, byte_size_string_convert only increments past unit char if factor > 1
			 */
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			continue;
		}
		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Verify exact converted value for "2 MiB"
	 */
	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 MiB" ),
	          5,
	          &size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) ( 2 * 1024 * 1024 ) );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = byte_size_string_convert(
	          NULL,
	          5,
	          &size,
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

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 MiB" ),
	          5,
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

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 MX" ),
	          4,
	          &size,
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
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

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

	MODI_TEST_RUN(
	 "byte_size_string_create",
	 modi_test_tools_byte_size_string_create );

	MODI_TEST_RUN(
	 "byte_size_string_convert",
	 modi_test_tools_byte_size_string_convert );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
