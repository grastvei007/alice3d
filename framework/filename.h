
/*
 * =====================================================================================
 *
 *       Filename:  filename.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  09/06/2009 09:49:00 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef FILENAME_H
#define FILENAME_H

#include <framework/types.h>
#include <string>

ALICE_BEGIN

/** \class Filename

    \brief Holds a filename

    The filename container updates a filename to use ALICE_DATADIR environment
    variable. Then a file is loaded relativ to the root of the directory ALICE_DATADIR
    points at.


**/
class Filename{
    public:
        Filename();
        Filename(const char *filename);
        Filename(const Filename &filename);
        ~Filename();

        const std::string& GetFilename() const;

        void operator=(const char* filename);
        Filename& operator=(const Filename &filename);

    private:
        std::string m_filename;
};


ALICE_END


#endif
