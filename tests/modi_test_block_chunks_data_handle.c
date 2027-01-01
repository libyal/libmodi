/*
 * Library block_chunks_data_handle type test program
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

#include "modi_test_functions.h"
#include "modi_test_libbfio.h"
#include "modi_test_libcerror.h"
#include "modi_test_libmodi.h"
#include "modi_test_macros.h"
#include "modi_test_memory.h"
#include "modi_test_unused.h"

#include "../libmodi/libmodi_block_chunks_data_handle.h"
#include "../libmodi/libmodi_definitions.h"
#include "../libmodi/libmodi_io_handle.h"
#include "../libmodi/libmodi_libfdata.h"

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

/* Tests the libmodi_block_chunks_data_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int modi_test_block_chunks_data_handle_initialize(
     void )
{
	libcerror_error_t *error                        = NULL;
	libmodi_block_chunks_data_handle_t *data_handle = NULL;
	libmodi_io_handle_t *io_handle                  = NULL;
	int result                                      = 0;

#if defined( HAVE_MODI_TEST_MEMORY )
	int number_of_malloc_fail_tests                 = 3;
	int number_of_memset_fail_tests                 = 1;
	int test_number                                 = 0;
#endif

	/* Initialize test
	 */
	result = libmodi_io_handle_initialize(
	          &io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libmodi_block_chunks_data_handle_initialize(
	          &data_handle,
	          io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_block_chunks_data_handle_free(
	          &data_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmodi_block_chunks_data_handle_initialize(
	          NULL,
	          io_handle,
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

	data_handle = (libmodi_block_chunks_data_handle_t *) 0x12345678UL;

	result = libmodi_block_chunks_data_handle_initialize(
	          &data_handle,
	          io_handle,
	          &error );

	data_handle = NULL;

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmodi_block_chunks_data_handle_initialize(
	          &data_handle,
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

#if defined( HAVE_MODI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libmodi_block_chunks_data_handle_initialize with malloc failing
		 */
		modi_test_malloc_attempts_before_fail = test_number;

		result = libmodi_block_chunks_data_handle_initialize(
		          &data_handle,
		          io_handle,
		          &error );

		if( modi_test_malloc_attempts_before_fail != -1 )
		{
			modi_test_malloc_attempts_before_fail = -1;

			if( data_handle != NULL )
			{
				libmodi_block_chunks_data_handle_free(
				 &data_handle,
				 NULL );
			}
		}
		else
		{
			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MODI_TEST_ASSERT_IS_NULL(
			 "data_handle",
			 data_handle );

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
		/* Test libmodi_block_chunks_data_handle_initialize with memset failing
		 */
		modi_test_memset_attempts_before_fail = test_number;

		result = libmodi_block_chunks_data_handle_initialize(
		          &data_handle,
		          io_handle,
		          &error );

		if( modi_test_memset_attempts_before_fail != -1 )
		{
			modi_test_memset_attempts_before_fail = -1;

			if( data_handle != NULL )
			{
				libmodi_block_chunks_data_handle_free(
				 &data_handle,
				 NULL );
			}
		}
		else
		{
			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MODI_TEST_ASSERT_IS_NULL(
			 "data_handle",
			 data_handle );

			MODI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_MODI_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libmodi_io_handle_free(
	          &io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( data_handle != NULL )
	{
		libmodi_block_chunks_data_handle_free(
		 &data_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libmodi_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_block_chunks_data_handle_free function
 * Returns 1 if successful or 0 if not
 */
int modi_test_block_chunks_data_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libmodi_block_chunks_data_handle_free(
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
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libmodi_block_chunks_data_handle_append_segment function
 * Returns 1 if successful or 0 if not
 */
int modi_test_block_chunks_data_handle_append_segment(
     void )
{
	libcerror_error_t *error                        = NULL;
	libmodi_block_chunks_data_handle_t *data_handle = NULL;
	libmodi_io_handle_t *io_handle                  = NULL;
	int result                                      = 0;

	/* Initialize test
	 */
	result = libmodi_io_handle_initialize(
	          &io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_block_chunks_data_handle_initialize(
	          &data_handle,
	          io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libmodi_block_chunks_data_handle_append_segment(
	          data_handle,
	          0,
	          0,
	          512,
	          0,
	          512,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_block_chunks_data_handle_append_segment(
	          data_handle,
	          0,
	          0,
	          0,
	          LIBFDATA_RANGE_FLAG_IS_SPARSE,
	          512,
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
	result = libmodi_block_chunks_data_handle_append_segment(
	          NULL,
	          0,
	          0,
	          512,
	          0,
	          512,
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

	result = libmodi_block_chunks_data_handle_append_segment(
	          data_handle,
	          0,
	          -1,
	          512,
	          0,
	          512,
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
	result = libmodi_block_chunks_data_handle_free(
	          &data_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_io_handle_free(
	          &io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( data_handle != NULL )
	{
		libmodi_block_chunks_data_handle_free(
		 &data_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libmodi_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_block_chunks_data_handle_read_segment_data function
 * Returns 1 if successful or 0 if not
 */
int modi_test_block_chunks_data_handle_read_segment_data(
     void )
{
	uint8_t backing_data[ 1024 ];
	uint8_t read_buffer[ 1024 ];

	libbfio_handle_t *file_io_handle                = NULL;
	libcerror_error_t *error                        = NULL;
	libmodi_block_chunks_data_handle_t *data_handle = NULL;
	libmodi_io_handle_t *io_handle                  = NULL;
	void *memset_result                             = NULL;
	size_t byte_index                               = 0;
	ssize_t read_count                              = 0;
	int result                                      = 0;

	/* Initialize test
	 */
	for( byte_index = 0;
	     byte_index < 1024;
	     byte_index++ )
	{
		backing_data[ byte_index ] = (uint8_t) ( ( byte_index * 7 + 3 ) & 0xff );
	}
	result = libmodi_io_handle_initialize(
	          &io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_block_chunks_data_handle_initialize(
	          &data_handle,
	          io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_block_chunks_data_handle_append_segment(
	          data_handle,
	          0,
	          0,
	          512,
	          0,
	          512,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_block_chunks_data_handle_append_segment(
	          data_handle,
	          0,
	          512,
	          512,
	          0,
	          512,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = modi_test_open_file_io_handle(
	          &file_io_handle,
	          backing_data,
	          1024,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading across multiple chunks
	 */
	read_count = libmodi_block_chunks_data_handle_read_segment_data(
	              data_handle,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              700,
	              0,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 700 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          backing_data,
	          700 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test reading remaining data up to EOF
	 */
	read_count = libmodi_block_chunks_data_handle_read_segment_data(
	              data_handle,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              512,
	              0,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 324 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          &( backing_data[ 700 ] ),
	          324 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test reading at EOF returns 0
	 */
	read_count = libmodi_block_chunks_data_handle_read_segment_data(
	              data_handle,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              512,
	              0,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading sparse segment
	 */
	data_handle->current_offset = 0;

	memset_result = memory_set(
	                 read_buffer,
	                 0xaa,
	                 128 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	read_count = libmodi_block_chunks_data_handle_read_segment_data(
	              data_handle,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              128,
	              LIBFDATA_RANGE_FLAG_IS_SPARSE,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 128 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 0 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 127 ]",
	 read_buffer[ 127 ],
	 0 );

	/* Test error cases
	 */
	read_count = libmodi_block_chunks_data_handle_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              128,
	              0,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	data_handle->current_offset = -1;

	read_count = libmodi_block_chunks_data_handle_read_segment_data(
	              data_handle,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              128,
	              0,
	              0,
	              &error );

	data_handle->current_offset = 0;

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libmodi_block_chunks_data_handle_read_segment_data(
	              data_handle,
	              file_io_handle,
	              -1,
	              0,
	              read_buffer,
	              128,
	              0,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libmodi_block_chunks_data_handle_read_segment_data(
	              data_handle,
	              file_io_handle,
	              0,
	              0,
	              NULL,
	              128,
	              0,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libmodi_block_chunks_data_handle_read_segment_data(
	              data_handle,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test reading with invalid file IO handle on uncached chunk
	 */
	result = libmodi_block_chunks_data_handle_append_segment(
	          data_handle,
	          0,
	          1024,
	          512,
	          0,
	          512,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_handle->data_size      = 0;
	data_handle->current_offset = 1024;

	read_count = libmodi_block_chunks_data_handle_read_segment_data(
	              data_handle,
	              NULL,
	              0,
	              0,
	              read_buffer,
	              128,
	              0,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = modi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_block_chunks_data_handle_free(
	          &data_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_io_handle_free(
	          &io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( data_handle != NULL )
	{
		libmodi_block_chunks_data_handle_free(
		 &data_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libmodi_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_block_chunks_data_handle_seek_segment_offset function
 * Returns 1 if successful or 0 if not
 */
int modi_test_block_chunks_data_handle_seek_segment_offset(
     void )
{
	libcerror_error_t *error                        = NULL;
	libmodi_block_chunks_data_handle_t *data_handle = NULL;
	libmodi_io_handle_t *io_handle                  = NULL;
	off64_t offset                                  = 0;
	int result                                      = 0;

	/* Initialize test
	 */
	result = libmodi_io_handle_initialize(
	          &io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_block_chunks_data_handle_initialize(
	          &data_handle,
	          io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	offset = libmodi_block_chunks_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          0,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmodi_block_chunks_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          256,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 256 );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "data_handle->current_offset",
	 data_handle->current_offset,
	 (int64_t) 256 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libmodi_block_chunks_data_handle_seek_segment_offset(
	          NULL,
	          NULL,
	          0,
	          0,
	          0,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libmodi_block_chunks_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          -1,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmodi_block_chunks_data_handle_free(
	          &data_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_io_handle_free(
	          &io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( data_handle != NULL )
	{
		libmodi_block_chunks_data_handle_free(
		 &data_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libmodi_io_handle_free(
		 &io_handle,
		 NULL );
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
	 "libmodi_block_chunks_data_handle_initialize",
	 modi_test_block_chunks_data_handle_initialize );

	MODI_TEST_RUN(
	 "libmodi_block_chunks_data_handle_free",
	 modi_test_block_chunks_data_handle_free );

	MODI_TEST_RUN(
	 "libmodi_block_chunks_data_handle_append_segment",
	 modi_test_block_chunks_data_handle_append_segment );

	MODI_TEST_RUN(
	 "libmodi_block_chunks_data_handle_read_segment_data",
	 modi_test_block_chunks_data_handle_read_segment_data );

	MODI_TEST_RUN(
	 "libmodi_block_chunks_data_handle_seek_segment_offset",
	 modi_test_block_chunks_data_handle_seek_segment_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */
}
