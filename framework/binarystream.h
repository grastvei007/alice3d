/*
 * =====================================================================================
 *
 *       Filename:  binarystream.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  07/12/2009 12:32:00 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef BINARYSTREAM_H
#define BINARYSTREAM_H

#include <framework/types.h>
#include <framework/Bitfields.h>

#include <iostream>
#include <fstream>

ALICE_BEGIN

class BinaryStream{
    public:
        BinaryStream();
        ~BinaryStream();

        void Open(const char *filename, Bitfields flag);
        void Close();

        BinaryStream& operator << (const float f);
        BinaryStream& operator << (const int i);
        BinaryStream& operator << (const char c);
        BinaryStream& operator << (const short s);


        bool operator >> (float &f);
        bool operator >> (int &i);
        bool operator >> (char &c);
        bool operator >> (short &s);

    private:
        int m_cpu;
        int m_file;

        std::fstream m_filestream;

    private:
        void Write(unsigned char *buffer, int size);
        void Read(unsigned char *buffer, int size);
};


ALICE_END

#endif

