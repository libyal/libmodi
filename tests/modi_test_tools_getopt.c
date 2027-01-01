/*
 * Tools getopt functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "modi_test_macros.h"
#include "modi_test_unused.h"

#include "../moditools/moditools_getopt.h"

/* The test options used by the tests
 */
static const moditools_option_t modi_test_tools_getopt_options[] =
{
	{ 'c', "codepage", "The ASCII codepage" },
	{ 'h', NULL, "Print the usage information" },
	{ 0, "source", "The source image" },
	{ 'v', NULL, NULL }
};

/* Tests the moditools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = moditools_getopt_get_options_string(
	          modi_test_tools_getopt_options,
	          4,
	          options_string,
	          sizeof( options_string ) );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	MODI_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "c:h" ),
	                  3 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = moditools_getopt_get_options_string(
	          modi_test_tools_getopt_options,
	          0,
	          options_string,
	          sizeof( options_string ) );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = moditools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          sizeof( options_string ) );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = moditools_getopt_get_options_string(
	          modi_test_tools_getopt_options,
	          4,
	          NULL,
	          sizeof( options_string ) );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = moditools_getopt_get_options_string(
	          modi_test_tools_getopt_options,
	          4,
	          options_string,
	          0 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = moditools_getopt_get_options_string(
	          modi_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the moditools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_getopt_wrapped_fprint(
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
	 * The function should return without printing anything
	 */
	moditools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	moditools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	moditools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping a text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "modi_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	moditools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "modi_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	MODI_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	compare_result = narrow_string_compare(
	                  buffer,
	                  "The quick brown fox",
	                  19 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 20 ]",
	 (uint8_t) buffer[ 20 ],
	 (uint8_t) '\n' );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	MODI_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	/* Test wrapping a text with indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "modi_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	moditools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "modi_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	MODI_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 17 ]",
	 (uint8_t) buffer[ 17 ],
	 (uint8_t) '\t' );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 18 ]",
	 (uint8_t) buffer[ 18 ],
	 (uint8_t) ' ' );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 21 ]",
	 (uint8_t) buffer[ 21 ],
	 (uint8_t) ' ' );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 22 ]",
	 (uint8_t) buffer[ 22 ],
	 (uint8_t) 'f' );

	result = file_stream_close(
	          file_stream );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the moditools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	moditools_getopt_usage_fprint(
	 NULL,
	 "moditest",
	 "Test description",
	 modi_test_tools_getopt_options,
	 4 );

	moditools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 modi_test_tools_getopt_options,
	 4 );

	moditools_getopt_usage_fprint(
	 stdout,
	 "moditest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing the usage information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "modi_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	moditools_getopt_usage_fprint(
	 file_stream,
	 "moditest",
	 "Test description",
	 modi_test_tools_getopt_options,
	 4 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "modi_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	MODI_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "codepage",
	                 8 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 6 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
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
	 "moditools_getopt_get_options_string",
	 modi_test_tools_getopt_get_options_string );

	MODI_TEST_RUN(
	 "moditools_getopt_wrapped_fprint",
	 modi_test_tools_getopt_wrapped_fprint );

	MODI_TEST_RUN(
	 "moditools_getopt_usage_fprint",
	 modi_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
