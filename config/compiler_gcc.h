/*
 * =====================================================================================
 *
 *       Filename:  compiler_gcc.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  05/23/2009 07:56:05 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


/// \brief The current file name string.
#define CURRENT_FILE  __FILE__

/// \brief The current line number.
#define CURRENT_LINE  __LINE__


/// 64-bit signed integer type.
typedef long long int int64;
/// 64-bit unsigned integer type.
typedef unsigned long long int uint64;


#define PACK_STRUCT	__attribute__((packed))
