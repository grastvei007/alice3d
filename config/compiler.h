/*
 * =====================================================================================
 *
 *       Filename:  compiler.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  05/23/2009 07:55:49 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#if   defined(__GNUC__)
#	if defined(__CYGWIN__)
#		define COMPILER_TYPE  COMPILER_GNUC_CYGWIN
#	elif defined(__MINGW__) || defined(__MINGW32__) || defined(__MINGW64__)
#		define COMPILER_TYPE  COMPILER_GNUC_MINGW
#	else
#		define COMPILER_TYPE  COMPILER_GNUC
#	endif
#   include <alice/config/compiler_gcc.h>
#else
#	define COMPILER_TYPE      COMPILER_UNKNOWN
#endif
