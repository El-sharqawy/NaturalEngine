#include "BackEnd.h"
#include "GLFW.h"
#include <GLFW/glfw3.h>

#define NOMINMAX
#ifdef _WIN32
#include <windows.h>
#include <tlhelp32.h>
#endif

// Prevent accidentally selecting integrated GPU
// This is a workaround for AMD and NVIDIA GPUs to ensure that the high-performance GPU is used.
extern "C"
{
    __declspec(dllexport) unsigned __int32 AmdPowerXpressRequestHighPerformance = 0x1;
    __declspec(dllexport) unsigned __int32 NvOptimusEnablement = 0x1;
}

CBackEnd::CBackEnd()
{
    m_eAPI = ERenderingAPI::API_NONE;
    m_iPresentTargetWidth = 0;
    m_iPresentTargetHeight = 0;
    m_bIsRenderDocFound = false;
    m_bIsRenderDocActive = false;

    m_pGLFW = nullptr;
}

CBackEnd::~CBackEnd()
{
    m_eAPI = ERenderingAPI::API_NONE;
    m_iPresentTargetWidth = 0;
    m_iPresentTargetHeight = 0;
    m_bIsRenderDocFound = false;
    m_bIsRenderDocActive = false;

    if (m_pGLFW)
    {
        delete m_pGLFW;
        m_pGLFW = nullptr;
    }
}

bool CBackEnd::InitializeBackEnd(ERenderingAPI api, EWindowMode windowMode)
{
    m_eAPI = api;
    m_pGLFW = new CGLFW();

    if (api == ERenderingAPI::API_OPENGL)
    {
        if (!m_pGLFW->InitializeGLFW(api, windowMode))
        {
            return (false);
        }
    }
    else if (api == ERenderingAPI::API_VULKAN)
    {
        // Initialize Vulkan
    }

    glfwShowWindow(GetCurrentWindow());
    return (true);
}

void CBackEnd::BeginFrame()
{
    m_pGLFW->BeginFrame(m_eAPI);
}

void CBackEnd::EndFrame()
{
    m_pGLFW->EndFrame(m_eAPI);
}

void CBackEnd::UpdateGame()
{
    // Update here
}

const ERenderingAPI& CBackEnd::GetRenderingAPI()
{
    return (m_eAPI);
}

void CBackEnd::SetRenderingAPI(const ERenderingAPI& api)
{
    m_eAPI = api;
}

void CBackEnd::SetCursor(GLint iCursor)
{
    m_pGLFW->SetCursor(iCursor);
}

GLint CBackEnd::GetPresentTargetWidth() const
{
    return (m_iPresentTargetWidth);
}

GLint CBackEnd::GetPresentTargetHeight() const
{
    return (m_iPresentTargetHeight);
}

void CBackEnd::SetPresentTargetSize(GLint iWidth, GLint iHeight)
{
    m_iPresentTargetWidth = iWidth;
    m_iPresentTargetHeight = iHeight;
}

CGLFW* CBackEnd::GetGLFW()
{
    return (m_pGLFW);
}

GLFWwindow* CBackEnd::GetCurrentWindow()
{
    return (m_pGLFW->GetWindow());
}

