//#include <alice/renderdevice/RenderDevice.hpp>
#include <renderdevice/Device.h>

ALICE_BEGIN

RenderDevice* RenderDevice::m_instance = NULL;

RenderDevice* RenderDevice::Instance(RenderDeviceType type){
	if(m_instance == NULL){
		std::cout <<  "Initialize Render Device" << std::endl;
        Device *device = new Device(type);
		m_instance = (RenderDevice*)device;
	}else{
		//std::cout << "Using an already existing Render Device" << std::endl;
	}
	return m_instance;
}

ALICE_END
