/*
 * Device_init.cpp
 *
 *  Created on: Apr 4, 2009
 *      Author: steini
 */

#include <renderdevice/Device.h>
#include <math/include/vector.h>
#include <renderdevice/render/light.h>
#include <renderdevice/render/renderBsp.h>
#include <renderdevice/environment/renderheightmap.h>
//#include "cg/Shadder.h"

/*
static CGcontext CgContext;
static CGprofile CgVertexProfile;
static CGprofile CgFragmentProfile;
*/
//static CGparameter a;


ALICE_BEGIN

void Device::Init(){
    m_useShadowMap = false;
	m_height = 480;
	m_width = 640;
	m_perspective = ALICE_PERSPECTIVE;
	// set values to all viewports to prevent errors.
	// for activation of non existing viewport.
    ALICE_VIEWPORT vp;
    vp.x = 0;
    vp.y = 0;
    vp.width = m_width;
    vp.height = m_height;
    for(int i=0; i<4; i++){
        SetViewPort(&vp, i);
    }
	Prepare2D();
	SetClippingPlanes(0.1, 1000);
	InitStage(45, NULL, 0);

	CalcViewProjMatrix();
	CalcWorldViewProjMatrix();
}

void Device::InitSDL(){
	/* initialize SDL */
    	if ( SDL_Init( SDL_INIT_VIDEO ) < 0 ){
		fprintf( stderr, "Video initialization failed: %s\n",
			SDL_GetError( ) );
		SDL_Quit( );
	}
	int videoFlags;
	/* the flags to pass to SDL_SetVideoMode */
	videoFlags  = SDL_OPENGL;          /* Enable OpenGL in SDL */
	videoFlags |= SDL_GL_DOUBLEBUFFER; /* Enable double buffering */
	videoFlags |= SDL_HWPALETTE;       /* Store the palette in hardware */
	videoFlags |= SDL_RESIZABLE;       /* Enable window resizing */

	const SDL_VideoInfo *videoInfo = SDL_GetVideoInfo();

	/* This checks to see if surfaces can be stored in memory */
	if ( videoInfo->hw_available )
	videoFlags |= SDL_HWSURFACE;
	else
	videoFlags |= SDL_SWSURFACE;

	/* This checks if hardware blits can be done */
	if ( videoInfo->blit_hw )
	videoFlags |= SDL_HWACCEL;

	/* Sets up OpenGL double buffering */
	SDL_GL_SetAttribute( SDL_GL_DOUBLEBUFFER, 1 );

	/*SDL_GL_SetAttribute(SDL_GL_RED_SIZE,   5 );
	SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 5 );
	SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE,  5 );
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);
	SDL_GL_SetAttribute( SDL_GL_STENCIL_SIZE, 1 );*/

	/* get a SDL surface */
	surface = SDL_SetVideoMode( m_width, m_height, 16,
				videoFlags );



	/* Verify there is a surface */
	if ( !surface )
	{
		fprintf( stderr,  "Video mode set failed: %s\n", SDL_GetError( ) );
		//Quit( 1 );
	}


	/* Set the title bar in environments that support it */
	SDL_WM_SetCaption("Alice3D", NULL);
}

void Device::InitGL(){
 /* Enable smooth shading */
	glShadeModel( GL_SMOOTH );

	/* Set the background black */
	glClearColor( 0.0f, 0.0f, 0.0f, 0.0f );

	/* Depth buffer setup */
	glClearDepth( 1.0f );

	/* Enables Depth Testing */
	glEnable( GL_DEPTH_TEST );

	/* The Type Of Depth Test To Do */
	glDepthFunc( GL_LEQUAL );

	/* Really Nice Perspective Calculations */
	glHint( GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST );

	glPolygonMode(GL_FRONT_AND_BACK, GL_POLYGON);

//	float ratio = m_width/m_height;
	//glViewport(0,0, (GLsizei)m_width, (GLsizei)m_height);
	//glMatrixMode( GL_PROJECTION );
	//glLoadIdentity();
	//gluPerspective(45.0, ratio, m_near, m_far);
    //glMultMatrixf( m_projP[0].toArray() );
	//glMatrixMode( GL_MODELVIEW );

	/*float t[16];
	glGetFloatv(GL_PROJECTION_MATRIX,t);
	   std::cout << "Debu-projection" << std::endl <<
    t[0] << " " << t[4] << " " << t[8] << " " << t[12] << std::endl  <<
    t[1] << " " << t[5] << " " << t[9] << " " << t[13] << std::endl <<
    t[2] << " " << t[6] << " " << t[10] << " " << t[14] << std::endl <<
    t[3] << " " << t[7] << " " << t[11] << " " << t[15] << std::endl;

    std::cout << "My matrix: " << std::endl << m_projP[0] << std::endl;
    std::cout << m_view3D << std::endl;
    std::cout << "view-proj" << std::endl << m_viewProj << std::endl;*/

    char *str = NULL;
    char *token = NULL;

    str = (char*)glGetString(GL_VENDOR);
    if(str)
    {
        m_vendor = str;
    }

    str = (char*)glGetString(GL_RENDERER);
    if(str)
    {
        m_renderer = str;
    }

    str = (char*)glGetString(GL_VERSION);
    if(str)
    {
        m_version = str;
    }

    str = (char*)glGetString(GL_EXTENSIONS);
    if(str){
        token = strtok((char*)str, " ");
        while(token){
            m_extensions.push_back( token );
            token = strtok(0, " ");
        }
    }

    PrintInfo();
    std::cout << "Extensions:" << std::endl;

    // Setup extensions
    //VBO
    SetupVBO();
    // FBO
    SetupFBO();


}

void Device::InitStage(float FOV, ALICE_VIEWPORT *vp, int stage){
    if(vp){
        m_vp[stage].x = vp->x;
        m_vp[stage].y = vp->y;
        m_vp[stage].width = vp->width;
        m_vp[stage].height = vp->height;
    }
    float aspect =   (float)m_vp[stage].width / m_vp[stage].height;
    CalculatePerspectiveMatrix(FOV, aspect, &m_projP[stage] );
//float left, float right, float top, float bottom,float zNear, float zFar, Matrix4 *pMatrix
    CalculateOrthographicMatrix(-0.5*m_vp[stage].width, 0.5*m_vp[stage].width,
                                0.5*m_vp[stage].height, -0.5*m_vp[stage].height,
                                m_near, m_far,
                                &m_projO[stage] );




}

/** \brief Replace the perspective matrix.

**/
void Device::SetPerspective(perspectiv_types p, const Matrix4 &mtx){
    m_mode = p;

    glMatrixMode(GL_PROJECTION);
    //glLoadIdentity();
    glLoadMatrixf(mtx.toArray() );
    glMatrixMode( GL_MODELVIEW );
}

void Device::Prepare2D(){
    m_proj2D[0] = 2.0/(float)m_width;
    m_proj2D[5] = 2.0/(float)m_height;
    m_proj2D[10] = 1.0/(m_far - m_near);
    m_proj2D[14] = -m_near*(1.0/(m_far-m_near));

    float tx = -((int)m_width) + m_width *0.5;
    float ty = m_height - m_height *0.5;
    float tz = m_near + 0.1;

    m_view2D[5] = -1.0;
    m_view2D[12] = tx;
    m_view2D[13] = ty;
    m_view2D[14] = tz;
}

/** \brief Set the position and orientation of a camera.

    \param[vcRight] camera right vector.
    \param[vcUp] camera up vector.
    \param[vcDir] camera forward vector.
    \param[vcPoint] camera position.

    From these parameters the view matrix is constructed. The viewer local coordinate system is constructed
    as follow: Right is the viewers right hand. Up is the viewers up axis.
    Dir is the views back axis, means the view is looking in the neagativ direction of this axis. (Dir is out of
    the viewes ass). Position is the viewers location in world space.

    \warning All direction vectors need to be normalized.

**/
bool Device::SetView3D(const Vector3 &vcRight, const Vector3 &vcUp, const Vector3 &vcDir, const Vector3 &vcPoint){
    if(m_running) return false;

   // Vector3 t = vcDir * -1;


    m_view3D[_11] = vcRight[0];     m_view3D[_21] = vcRight[1];     m_view3D[_31] = vcRight[2];   m_view3D[_41] =   -(vcRight * vcPoint);
    m_view3D[_12] = vcUp[0];        m_view3D[_22] = vcUp[1];        m_view3D[_32] = vcUp[2];    m_view3D[_42] =     -(vcUp * vcPoint);
    m_view3D[_13] = vcDir[0];       m_view3D[_23] = vcDir[1];       m_view3D[_33] = vcDir[2];   m_view3D[_43] =     -(vcDir * vcPoint);
    m_view3D[_14] =                 m_view3D[_24] =                 m_view3D[_34] = 0.0;        m_view3D[_44] =     1.0;


//#if DEBUG
    std::cout << "View Matrix" << std::endl;
    std::cout << m_view3D << std::endl;
//#endif
    CalcViewProjMatrix();
    CalcWorldViewProjMatrix();
    return true;
}

void Device::CalcViewProjMatrix(){
    Matrix4 A;
    Matrix4 B;

    if(m_mode == ALICE_TWOD){
        A = m_proj2D;
        B = m_view2D;
    }else{
        B = m_view3D;

        if(m_mode == ALICE_PERSPECTIVE){
            A = m_projP[m_stage];
        }else{
            A = m_projO[m_stage];
        }
    }

    m_viewProj = A * B;

}

void Device::CalcWorldViewProjMatrix(){
    Matrix4 proj;
    Matrix4 view;
    Matrix4 world;

    world = m_world;

    if(m_mode == ALICE_TWOD){
        proj = m_proj2D;
        view = m_view2D;
    }else{
        view = m_view3D;
        if(m_mode == ALICE_PERSPECTIVE){
            proj = m_projP[m_stage];
        }else{
            proj = m_projO[m_stage];
        }
    }

    m_worldViewProj = world * view * proj;

}

/** \brief Set the camera to look at a given point.

    \param[vcPos] camera position.
    \param[vcPoint] the point the camera looks at.
    \param[vcWorldUp] the up vector in world space.

**/
bool Device::SetViewLookAt(const Vector3 &vcPos, const Vector3 &vcPoint, const Vector3 &vcWorldUp){
    Vector3 vcDir;
    Vector3 vcTemp;
    Vector3 vcUp;

    vcDir =  vcPos - vcPoint ;
    std::cout << vcDir << std::endl;
    vcDir.Normalize();
    std::cout << vcDir << std::endl;

    float dot = vcWorldUp * vcDir;
    vcTemp = vcDir * dot;
    vcUp = vcWorldUp - vcTemp;
    float L = vcUp.GetLength();

    // if it is to shor use y axis.
    if(L < EPSILON_E6){
        Vector3 vcY;
        vcY.Set(0.0, 1.0, 0.0);
        vcTemp = vcDir * vcDir[1];
        vcUp = vcY - vcTemp;
        L = vcUp.GetLength();
        //still to short? take z axis.
        if(L < EPSILON_E6){
            vcY.Set(0.0, 0.0, 1.0);
            vcTemp = vcDir * vcDir[2];
            vcUp = vcY - vcTemp;

            L = vcUp.GetLength();
            if(L< EPSILON_E6) return false;

        }
    }
    vcUp /= L;
    std::cout << "up: " <<  vcUp << std::endl;
    // right vector
    Vector3 vcRight;
    vcRight.Cross(vcUp, vcDir);
   // vcRight.Cross(vcDir, vcUp);
    std::cout << "right: " << vcRight << std::endl;
    SetView3D(vcRight, vcUp, vcDir, vcPos);
    return true;
}

void Device::SetClippingPlanes(float near, float far){
    m_far = far;
    m_near = near;
    // test values.
    if(m_near <= 0.0) m_near = 0.1;
    if(m_far <= 1.0) m_far = 1.0;

    if(m_near > m_far){
        m_near = m_far;
        m_far = m_near + 1.0;
    }

    Prepare2D();

    // ortogonal adjustment.
    float q = 1.0/(m_far-m_near);
    float x = -q * m_near;
    m_projO[0][10] = q;
    m_projO[1][10] = q;
    m_projO[2][10] = q;
    m_projO[3][10] = q;

    m_projO[0][14] = x;
    m_projO[1][14] = x;
    m_projO[2][14] = x;
    m_projO[3][14] = x;

    // perspective adjustment.

    q *= m_far;
    x = -q * m_near;

    m_projP[0][10] = q;
    m_projP[1][10] = q;
    m_projP[2][10] = q;
    m_projP[3][10] = q;

    m_projP[0][14] = x;
    m_projP[1][14] = x;
    m_projP[2][14] = x;
    m_projP[3][14] = x;
}

bool Device::SetMode(perspectiv_types mode, int stage){
//    ALICE_VIEWPORT vp;

    if( (stage > 3) || (stage < 0) ) stage = 0;

    //  a new mode?
    if(m_mode != mode)
        m_mode = mode;

    if(mode == ALICE_TWOD){
        SetPerspective(ALICE_TWOD, m_proj2D);
    }else{
        SetViewPort(stage);
        glMatrixMode( GL_PROJECTION );
        if( mode == ALICE_PERSPECTIVE){
            glLoadMatrixf(m_projP[stage].toArray() );
            SetPerspective(ALICE_PERSPECTIVE, m_projP[stage] );
        }else{
            SetPerspective(ALICE_ORTHOGONAL, m_projO[stage] );
        }
        glMatrixMode( GL_MODELVIEW );

    //CalcViewProjMatrix();
    //CalcWorldViewProjMatrix();
    }

    return true;
}

/** \brief Calculate a perspective matrix from the current settings.

    \param[Matrix4] pointer to a matrix where the perspective matrix are going to be stored.

*/
void Device::CalculatePerspectiveMatrix(float FOV, float aspect, Matrix4 *pMatrix){
    if(!pMatrix){
        std::cerr << "No matrix to store Prespective" << std::endl;
        return;
    }


    float sinFOV2 = sinf(FOV/2.0);
    float cosFOV2 = cosf(FOV/2.0);

    float cot = cosFOV2/sinFOV2;
#if DEBUG
    /*if( fabs(sinFOV2) < 0.01){
        std::cerr << "Error building perspective matrix - use another FOV" << std::endl;
        return;
    }*/
#endif
   // float f = 1.0 / tanf( FOV/2.0);
    float w = cot / (float)aspect;
    float h = cot;
    float Q = (m_near + m_far)/ (m_near - m_far);
    float v = -( (2*m_near*m_far)/(m_near-m_far) );
    /*
    std::cout << "aspect " << aspect << std::endl;
    float q = m_far / (m_near-m_far);
    float h = (m_near*m_far)/(m_near-m_far);*/
    pMatrix->Identity();
    pMatrix->Set(_11, w);
    pMatrix->Set(_22, h);
    pMatrix->Set(_33, Q);
    pMatrix->Set(_34, -1.0);
    pMatrix->Set(_43, v);

}

/** \brief Caclculate a ortho graphic matrix, and store it in pMatrix.


**/
void Device::CalculateOrthographicMatrix(float left, float right, float top, float bottom,float zNear, float zFar, Matrix4 *pMatrix){
    float tx =-(right+left)/(right-left);
	float ty =-(top+bottom)/(top-bottom);
	float tz =-(zFar+zNear)/(zFar-zNear);

	pMatrix->Identity();

    pMatrix->Set(_11, 2/(right-left) );
    pMatrix->Set(_22, 2/(top-bottom) );
    pMatrix->Set(_33, -2/(zFar-zNear) );

	pMatrix->Set(_41, tx);
	pMatrix->Set(_42, ty);
	pMatrix->Set(_43, tz);


}

/** \brief Set add a light to the scene.



**/
void Device::SetLight(alice_lights l, const Vector3 &pos, const Material *mtl){
    if(m_nLights == 0){
       m_lights = new Light *[ALICE_MAX_LIGHTS];
       for(int i=0; i<ALICE_MAX_LIGHTS; i++){
           m_lights[i] = NULL;
       }
    }
    m_nLights++;

    m_lights[l] = new Light();
    m_lights[l]->SetPosition(pos);
    if(mtl){
        m_lights[l]->SetMaterial(*mtl);
    }

}

/** \brief Convert an existing object into a vertex buffer object.

\param int Id to the object to convert.

This converts an existing object into an VBO. The id is the id used as refference
when an object is drawn to the screen.

**/
void Device::BuildVBO(int id){

//    unsigned int idVBO;
  //  glGenBuffersARB(1, &idVBO);

}


/** \brief Replace the standard coordinate system for 2D and orto perspective.

    Translate the 2 dimensional coordinate system, and make it easier to think.
    Lover left corner is (0, 0)
    heigt is y-axsis.
    width is x-axis.

**/
bool Device::Set2DcoordinateSystem(){
    if( m_mode != ALICE_PERSPECTIVE){
        Matrix4 trans;
        Vector3 halfscreen( -(m_width/2.0), -(m_height/2.0), 0);
        trans.SetTranslateVector(halfscreen);
        m_proj2D *= trans;
        SetPerspective(ALICE_TWOD, m_proj2D);
    }else{
        return false;
    }
    return true;
}


//
void Device::InitCg(){
#if 0 // No Cg at least for now
    CgContext = cgCreateContext();										// Create A New Context For Our Cg Program(s)

	// Validate Our Context Generation Was Successful
	if (CgContext == 0)
	{
		fprintf(stderr, "Failed To Create Cg Context\n");
		//exit(-1);													// We Cannot Continue
	}
	CgVertexProfile = cgGLGetLatestProfile(CG_GL_VERTEX);
	//m_CgVertexProfile = cgGLGetLatestProfile(CG_GL_VERTEX);
    if (CgVertexProfile == CG_PROFILE_UNKNOWN){
        std::cerr << "Invalid vertex profile" << std::endl;
        CGerror Error = cgGetError();
        std::cerr << cgGetErrorString(Error) << std::endl;
//        m_ok = false;
    //    exit(-1);													// We Cannot Continue
    }
    cgGLSetOptimalOptions(CgVertexProfile);



    CgFragmentProfile = cgGLGetLatestProfile(CG_GL_FRAGMENT);

    if( CgFragmentProfile == CG_PROFILE_UNKNOWN){
        std::cerr << "Unsupported Graphics Card! Could Not Find A Suitable Fragment Shader Profile!" << std::endl;
        CGerror Error = cgGetError();
//        m_ok = false;
        std::cerr << cgGetErrorString(Error) << std::endl;
      //  exit(-1);

    }
    cgGLSetOptimalOptions(CgFragmentProfile);


    /*if(m_bUseShadder){
        std::cout << "Cg alredy initialized" << std::endl;
        return;
    }
    std::cout << "Initialization Cg" << std::endl;
    m_shaddermanager = new Shadder();
    // test if the initialization sucessed.
    if( ! dynamic_cast<Shadder*>(m_shaddermanager)->isReady() ){
        delete m_shaddermanager; // if it fails clean up.
        std::cout << "CG initialization failed, cleaning up.. continue without shadder support. " << std::endl;
        return;
    }
    m_bUseShadder = true;*/
#endif
}

void Device::SetEnvironment(const Bsp &bsp){
    if(m_environment) delete m_environment;
    m_environment = new RenderBsp( bsp );
}

void Device::setEnvironment(const HeightMap &heightMap)
{
    if(m_environment) delete m_environment;
    m_environment = new RenderHeightMap( heightMap );
}

ALICE_END
