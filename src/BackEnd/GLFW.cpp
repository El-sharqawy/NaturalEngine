#include "GLFW.h"

#define GLFW_INCLUDE_VULKAN
#define GLFW_EXPOSE_NATIVE_WIN32

#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>
#include <string>

CGLFW::CGLFW()
{
	// Rendering API and Window Mode
	m_eWindowMode = EWindowMode::WINDOWED;
	m_eRenderingAPI = ERenderingAPI::API_OPENGL;

	// Window handles pointers
	m_pWindow = nullptr;
	m_pMonitor = nullptr;
	m_pVideoMode = nullptr;
	m_mCursors.clear();

	// Window state flags
	m_bIsInitialized = false;
	m_bForceCloseWindow = false;
	m_bIsWindowFocused = false;

	// Window dimensions
	m_iWindowWidth = 0;
	m_iWindowHeight = 0;
	m_iWindowWindowedWidth = 0;
	m_iWindowWindowedHeight = 0;
	m_iWindowFullScreenWidth = 0;
	m_iWindowFullScreenHeight = 0;

	// Current cursor type
	m_iCurrentCursor = GLFW_ARROW_CURSOR;
}

CGLFW::~CGLFW()
{
	Destroy();
}

bool CGLFW::InitializeGLFW(ERenderingAPI api, EWindowMode windowMode)
{
	if (!glfwInit())
	{
		sys_err("CGLFW::InitializeGLFW: Failed to initialize GLFW");
		return (m_bIsInitialized);
	}

	glfwSetErrorCallback([](int error, const char* description)
		{
			sys_log("CGLFW::InitializeGLFW: GLFW Error (%s): %s", std::to_string(error).c_str(), description);
		});

	if (api == ERenderingAPI::API_OPENGL)
	{
		// Request a specific version of OpenGL (4, 6)
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);

		// Specify that we want the modern "Core" profile, which excludes old, deprecated functions.
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		// This is very useful for development, It creates a special "debug context" that can provide much more detailed and helpful error messages from OpenGL.
		glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);

		// This disables multisample anti-aliasing (MSAA). If you were to set this to a value like 4 or 8, it would enable MSAA to make the edges of your rendered objects appear smoother.
		glfwWindowHint(GLFW_SAMPLES, 0);
	}
	else if (api == ERenderingAPI::API_VULKAN)
	{
		// This is the most important hint for Vulkan, It tells GLFW not to create an OpenGL context, You want a "blank" window surface because Vulkan manages its own context entirely.
		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

		// This allows the user to resize the window.
		glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
	}

	// The window will be created in an invisible state, You must manually call glfwShowWindow() to make it appear. 
	// This is a common technique to prevent a blank or flickering window from showing up while your application is still loading resources.
	glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);

	// When you eventually call glfwShowWindow(), the window will automatically be brought to the front and given input focus.
	glfwWindowHint(GLFW_FOCUS_ON_SHOW, GLFW_TRUE);

	// Resolution and window size
	m_pMonitor = glfwGetPrimaryMonitor();

	// Get the current video mode (resolution, color depth, refresh rate) of that monitor.
	m_pVideoMode = glfwGetVideoMode(m_pMonitor);

	// Request a framebuffer with the same red color channel depth as the monitor.
	glfwWindowHint(GLFW_RED_BITS, m_pVideoMode->redBits);

	// Request a framebuffer with the same green color channel depth as the monitor.
	glfwWindowHint(GLFW_GREEN_BITS, m_pVideoMode->greenBits);

	// Request a framebuffer with the same blue color channel depth as the monitor.
	glfwWindowHint(GLFW_BLUE_BITS, m_pVideoMode->blueBits);

	// Request a refresh rate that matches the monitor for smooth, tear-free rendering.
	glfwWindowHint(GLFW_REFRESH_RATE, m_pVideoMode->refreshRate);

	// Create a borderless window without a title bar or standard window controls (minimize, maximize, close).
	glfwWindowHint(GLFW_DECORATED, GLFW_TRUE);

	// Create a window with the specified width and height
	m_iWindowFullScreenWidth = m_pVideoMode->width;
	m_iWindowFullScreenHeight = m_pVideoMode->height;

	m_iWindowWindowedWidth = m_iWindowFullScreenWidth * 0.75f; // 75% of the full screen width
	m_iWindowWindowedHeight = m_iWindowFullScreenHeight * 0.75f; // 75% of the full screen height

	// Set Window Mode
	m_eWindowMode = windowMode;
	m_eRenderingAPI = api;

	// Create the window and its OpenGL context
	if (m_eWindowMode == EWindowMode::WINDOWED)
	{
		// Set the windowed mode dimensions to 75% of the full screen dimensions
		m_iWindowWidth = m_iWindowWindowedWidth;
		m_iWindowHeight = m_iWindowWindowedHeight;

		// Create a windowed mode window and its OpenGL context
		m_pWindow = glfwCreateWindow(m_iWindowWidth, m_iWindowHeight, "NaturalEngine", nullptr, nullptr);

		glfwSetWindowPos(m_pWindow, (m_pVideoMode->width - m_iWindowWidth) / 2, (m_pVideoMode->height - m_iWindowHeight) / 2);
		// glfwSetWindowPos(m_pWindow, 0, 0); // Set a fixed position for the window
	}
	else if (m_eWindowMode == EWindowMode::FULLSCREEN)
	{
		// Set the initial window dimensions to the full screen dimensions
		m_iWindowWidth = m_iWindowFullScreenWidth;
		m_iWindowHeight = m_iWindowFullScreenHeight;

		// Create a full screen window and its OpenGL context
		m_pWindow = glfwCreateWindow(m_iWindowWidth, m_iWindowHeight, "NaturalEngine", m_pMonitor, nullptr);
	}

	// Check if the window was created successfully
	if (m_pWindow == nullptr)
	{
		sys_err("CGLFW::InitializeGLFW: Failed to create GLFW window");
		glfwTerminate();
		return (m_bIsInitialized);
	}

	// Set window framebuffer size callback
	glfwSetFramebufferSizeCallback(m_pWindow, framebuffer_size_callback);

	// Setup Window Cursors
	m_mCursors[GLFW_ARROW_CURSOR] = glfwCreateStandardCursor(GLFW_ARROW_CURSOR);

	m_bIsInitialized = true;

	return (m_bIsInitialized);
}

void CGLFW::Destroy()
{
	if (GetWindowMode() == EWindowMode::FULLSCREEN)
	{
		SetWindowMode(EWindowMode::WINDOWED); // Switch to windowed mode before destroying the window
	}

	// Destroy cursors
	for (auto& cursor : m_mCursors)
	{
		if (cursor.second != nullptr)
		{
			glfwDestroyCursor(cursor.second);
		}
	}

	// Terminate GLFW, clearing any resources allocated by GLFW.
	glfwTerminate();
}

void CGLFW::SetWindowMode(const EWindowMode& windowMode)
{
	// Check if the requested window mode is the same as the current one
	if (windowMode == m_eWindowMode)
	{
		sys_log("CGLFW::SetWindowMode: Window mode is already set to the requested mode.");
		return;
	}

	if (windowMode == EWindowMode::WINDOWED)
	{
		// Set the window to windowed mode
		m_iWindowWidth = m_iWindowWindowedWidth;
		m_iWindowHeight = m_iWindowWindowedHeight;

		// Update the window mode in GLFW
		glfwSetWindowMonitor(m_pWindow, nullptr, 0, 0, m_iWindowWidth, m_iWindowHeight, m_pVideoMode->refreshRate);
		glfwSetWindowPos(m_pWindow, 0, 0); // Set a fixed position for the window
	}
	else if (windowMode == EWindowMode::FULLSCREEN)
	{
		// Set the window to full screen mode
		m_iWindowWidth = m_iWindowFullScreenWidth;
		m_iWindowHeight = m_iWindowFullScreenHeight;

		// Update the window mode in GLFW
		glfwSetWindowMonitor(m_pWindow, m_pMonitor, 0, 0, m_iWindowWidth - 1, m_iWindowHeight - 1, m_pVideoMode->refreshRate);
	}

	m_eWindowMode = windowMode; // Update the internal window mode state
}

void CGLFW::ToggleFullScreen()
{
	if (m_eWindowMode == EWindowMode::FULLSCREEN)
	{
		// Switch to windowed mode
		SetWindowMode(EWindowMode::WINDOWED);
	}
	else if (m_eWindowMode == EWindowMode::WINDOWED)
	{
		// Switch to full screen mode
		SetWindowMode(EWindowMode::FULLSCREEN);
	}
	else
	{
		sys_err("CGLFW::ToggleFullScreen: Invalid window mode");
	}
}

void CGLFW::ForceCloseWindow()
{
	m_bForceCloseWindow = true;
}

const EWindowMode& CGLFW::GetWindowMode() const
{
	return m_eWindowMode;
}

const ERenderingAPI& CGLFW::GetRenderingAPI() const
{
	return m_eRenderingAPI;
}

GLFWwindow* CGLFW::GetWindow() const
{
	return m_pWindow;
}

GLFWmonitor* CGLFW::GetMonitor() const
{
	return m_pMonitor;
}

const GLFWvidmode* CGLFW::GetVideoMode()
{
	return m_pVideoMode;
}

GLFWcursor* CGLFW::GetCurrentCursor() const
{
	auto it = m_mCursors.find(m_iCurrentCursor);
	return (it != m_mCursors.end()) ? it->second : nullptr;
}

GLFWcursor* CGLFW::GetCursor(GLint cursorType) const
{
	auto it = m_mCursors.find(cursorType);
	return (it != m_mCursors.end()) ? it->second : nullptr;
}

void CGLFW::SetCursor(GLint iCursor)
{
	m_iCurrentCursor = iCursor;
	glfwSetCursor(m_pWindow, m_mCursors[iCursor]);
}

bool CGLFW::IsInitializedWindow() const
{
	return (m_bIsInitialized);
}

bool CGLFW::IsForcedCloseWindow() const
{
	return (m_bForceCloseWindow);
}

bool CGLFW::IsFocusedWindow() const
{
	return (m_bIsWindowFocused);
}

bool CGLFW::IsMinimizedWindow() const
{
	GLint iWidth, iHeight;
	glfwGetFramebufferSize(m_pWindow, &iWidth, &iHeight);
	bool bIsMinimized = (iWidth == 0 || iHeight == 0);
	return (bIsMinimized);
}

bool CGLFW::IsWindowOpen() const
{
	return !(glfwWindowShouldClose(m_pWindow) || m_bForceCloseWindow);
}

GLint CGLFW::GetWindowWidth() const
{
	return (m_iWindowWidth);
}

GLint CGLFW::GetWindowHeight() const
{
	return (m_iWindowHeight);
}

GLint CGLFW::GetWindowWindowedWidth() const
{
	return (m_iWindowWindowedWidth);
}

GLint CGLFW::GetWindowWindowedHeight() const
{
	return (m_iWindowWindowedHeight);
}

GLint CGLFW::GetWindowFullScreenWidth() const
{
	return (m_iWindowFullScreenWidth);
}

GLint CGLFW::GetWindowFullScreenHeight() const
{
	return (m_iWindowFullScreenHeight);
}

GLint CGLFW::GetCurrentCursorType() const
{
	return (m_iCurrentCursor);
}

#if defined(_WIN32) || defined(_WIN64)
void* CGLFW::GetWin32Window()
{
	return glfwGetWin32Window(m_pWindow);
}
#endif

void CGLFW::MakeContextCurrent()
{
	glfwMakeContextCurrent(m_pWindow);
}

const std::vector<const char*> CGLFW::GetRequiredInstanceExtensions()
{
	const bool bPrintDebug = false;
	GLuint glfwExtensionCount = 0;
	const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
	if (!glfwExtensions)
	{
		sys_err("CGLFW::GetRequiredInstanceExtensions: Failed to get required instance extensions");
		return {};
	}

	std::vector<const char*> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);

	// Print Required Extensions
	if (bPrintDebug)
	{
		for (const auto& ext : extensions)
		{
			sys_log("Required Extension: %s", ext);
		}
	}
	return (extensions);
}

void CGLFW::BeginFrame(ERenderingAPI api)
{
	glfwPollEvents();

	// Query window focus
	GLint iFocused = glfwGetWindowAttrib(m_pWindow, GLFW_FOCUSED);
	m_bIsWindowFocused = (iFocused != 0);
}

void CGLFW::EndFrame(ERenderingAPI api)
{
	if (api == ERenderingAPI::API_OPENGL)
	{
		glfwSwapBuffers(m_pWindow);
	}
	else if (api == ERenderingAPI::API_VULKAN)
	{
		// Nothing required
	}
}

void CGLFW::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	// do nothing now?
}
