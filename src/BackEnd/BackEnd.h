#pragma once

#include <KHR/khrplatform.h> // This is small and safe to include in headers

#include <EngineEnums.hpp>

class CGLFW;
struct GLFWwindow;

class CBackEnd
{
public:
	CBackEnd();
	~CBackEnd();

	bool InitializeBackEnd(ERenderingAPI api, EWindowMode windowMode);

	void BeginFrame();
	void EndFrame();
	void UpdateGame();

	// Accessors Part
	const ERenderingAPI& GetRenderingAPI();
	void SetRenderingAPI(const ERenderingAPI& api);

	// Set Cursor
	void SetCursor(GLint iCursor);

	// Render Targets
	GLint GetPresentTargetWidth() const;
	GLint GetPresentTargetHeight() const;
	void SetPresentTargetSize(GLint iWidth, GLint iHeight);

	CGLFW* GetGLFW();
	GLFWwindow* GetCurrentWindow();

private:
	ERenderingAPI m_eAPI;
	GLint m_iPresentTargetWidth;
	GLint m_iPresentTargetHeight;
	bool m_bIsRenderDocFound;
	bool m_bIsRenderDocActive;

	// class Pointers
	CGLFW* m_pGLFW;
};