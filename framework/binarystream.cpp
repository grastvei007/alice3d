/*
 * =====================================================================================
 *
 *       Filename:  binarystream.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  07/12/2009 12:32:22 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <framework/binarystream.h>

#include <memory.h>

ALICE_BEGIN

#define ALICE_LITTLE_ENDIAN 0
#define ALICE_BIG_ENDIAN 1

BinaryStream::BinaryStream(){

    // tesiting cpu.
    unsigned char EndianTest[2] = {1,0};
	short x = *(short *)EndianTest;
	if( x == 1 )
		m_cpu = ALICE_LITTLE_ENDIAN;
	  else
	    m_cpu = ALICE_BIG_ENDIAN;
    // file is by default little endian.
    m_file = ALICE_LITTLE_ENDIAN;

    std::cout << "CPU: " << m_cpu << std::endl;

}

BinaryStream::~BinaryStream(){

}

/*void BinaryStream::Open(const char *filename, Bitfields flag){
    if(flag.CheckFlag( alice_open_read )){
        m_filestream.open(filename, std::ios_base::in);

    }else if( flag.CheckFlag( alice_open_write) ){
        m_filestream.open(filename, std::ios_base::out);

    }else{
        std::cerr << "Error opening file, " << filename << std::endl;
    }

}*/

void BinaryStream::Close(){
    m_filestream.flush();
    m_filestream.close();
}


BinaryStream& BinaryStream::operator << (const float f){

    std::cout << "Writing float: " << f << std::endl;
    unsigned char buffer[sizeof(float)];
  //  for(unsigned int i=0; i<sizeof(float); ++i){buffer[i] = 0;}
    //*buffer = *(unsigned char*)&te;
    memcpy(buffer, (void*)&f, sizeof(float) );
    for(int i=0; i<4; i++){ std::cout << (int)buffer[i] << std::endl;}
    Write(buffer, sizeof(float) );
    return *this;

}

BinaryStream& BinaryStream::operator << (const int i){
    unsigned char buffer[sizeof(int)];
    memcpy(buffer, (void*)&i, sizeof(int));
    Write(buffer, sizeof(int));
    return *this;
}


bool BinaryStream::operator >> (float &f){
    unsigned char buffer[sizeof(float)];
    Read(buffer, sizeof(float) );
    for(int i=0; i<4; i++){ std::cout << (int)buffer[i] << std::endl;}
    f = *(float*)buffer;
    return true;
}


void BinaryStream::Write(unsigned char *buffer, int size){
    std::cout << "Write" << std::endl;
    unsigned char temp[size];
	for(int i=0; i<size; ++i){
		if(m_file == ALICE_BIG_ENDIAN){
			if(m_cpu == ALICE_BIG_ENDIAN){
				temp[i] = buffer[i];// << out[1] << out[2] << out[3];

			}else{
				temp[i] = buffer[size-1-i];// << out[2] << out[1] << out[0];
			}
		}else{
			if(m_cpu == ALICE_BIG_ENDIAN){
				temp[i] = buffer[size-1-i];// << out[2] << out[1] << out[0];
			}else{
				temp[i] = buffer[i];// << out[1] << out[2] << out[3];
				std::cout << "temp[" << i << "] " << (int)temp[i] << std::endl;
			}
		}
	}

	m_filestream.write((const char*)temp, size);// << temp;
}


void BinaryStream::Read(unsigned char *buffer, int size){
    unsigned char temp[size];
    std::cout << "Read" << std::endl;
    m_filestream.read( (char*)temp, size);
    for(int i=0; i<size; i++){
        std::cout << temp[i] << std::endl;
        if( m_file == ALICE_LITTLE_ENDIAN){
            if( m_cpu == ALICE_LITTLE_ENDIAN ){
                buffer[i] = (unsigned char)temp[i];
                std::cout << "buffer[" << i << "] " << (int)buffer[i] << std::endl;
            }else{
                buffer[size-i-1] = temp[i];
            }
        }else{

        }
    }
   // buffer = temp;
}

#undef ALICE_LITTLE_ENDIAN
#undef ALICE_BIG_ENDIAN

ALICE_END

