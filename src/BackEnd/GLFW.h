#pragma once

#include <EngineEnums.hpp>
#include <vector>
#include <map>

#include <KHR/khrplatform.h> // This is small and safe to include in headers

#if defined(_WIN64)
#define sys_err(...) fprintf(stderr, __VA_ARGS__), fprintf(stderr, "\n")
#define sys_log(...) fprintf(stdout, __VA_ARGS__), fprintf(stdout, "\n")
#else
#define sys_err(...) fprintf(stderr, __VA_ARGS__), fprintf(stderr, "\n")
#define sys_log(...) fprintf(stdout, __VA_ARGS__), fprintf(stdout, "\n")
#endif

struct GLFWwindow;
struct GLFWmonitor;
struct GLFWvidmode;
struct GLFWcursor;

class CGLFW
{
public:
	CGLFW();
	~CGLFW();

	bool InitializeGLFW(ERenderingAPI api, EWindowMode windowMode);

	void Destroy();

	void SetWindowMode(const EWindowMode& windowMode);
	void ToggleFullScreen();
	void ForceCloseWindow();

	// Accessors
	const EWindowMode& GetWindowMode() const;
	const ERenderingAPI& GetRenderingAPI() const;

	GLFWwindow* GetWindow() const;
	GLFWmonitor* GetMonitor() const;
	const GLFWvidmode* GetVideoMode();
	GLFWcursor* GetCurrentCursor() const;
	GLFWcursor* GetCursor(GLint cursorType) const;

	void SetCursor(GLint iCursor);

	bool IsInitializedWindow() const;
	bool IsForcedCloseWindow() const;
	bool IsFocusedWindow() const;
	bool IsMinimizedWindow() const;
	bool IsWindowOpen() const;

	GLint GetWindowWidth() const;
	GLint GetWindowHeight() const;

	GLint GetWindowWindowedWidth() const;
	GLint GetWindowWindowedHeight() const;

	GLint GetWindowFullScreenWidth() const;
	GLint GetWindowFullScreenHeight() const;

	GLint GetCurrentCursorType() const;

	// Windows Only
#if defined(_WIN32) || defined(_WIN64)
	void* GetWin32Window();
#endif

	// OpenGL Only
	void MakeContextCurrent();

	// Vulkan Stuff
	const std::vector<const char*> GetRequiredInstanceExtensions();

	void BeginFrame(ERenderingAPI api);
	void EndFrame(ERenderingAPI api);

private:
	static void framebuffer_size_callback(GLFWwindow* window, int width, int height);

private:
	// Rendering API and Window Mode
	EWindowMode m_eWindowMode;
	ERenderingAPI m_eRenderingAPI;

	// Window handles pointers
	GLFWwindow* m_pWindow;
	GLFWmonitor* m_pMonitor;
	const GLFWvidmode* m_pVideoMode;
	std::map<GLint, GLFWcursor*> m_mCursors;
	
	// Window state flags
	bool m_bIsInitialized;
	bool m_bForceCloseWindow;
	bool m_bIsWindowFocused;
	 
	// Window dimensions
	GLint m_iWindowWidth;
	GLint m_iWindowHeight;
	GLint m_iWindowWindowedWidth;
	GLint m_iWindowWindowedHeight;
	GLint m_iWindowFullScreenWidth;
	GLint m_iWindowFullScreenHeight;

	// Current cursor type
	GLint m_iCurrentCursor;
};