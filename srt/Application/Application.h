#ifndef SRT_APPLICATION_H
#define SRT_APPLICATION_H

// ============================================================================
//
//	This is the platform specific implementation of an application
//
// ============================================================================
#include "Base.h"
#include "InputDevice.h"
#include <chrono>


namespace srt
{
	// ============================================================================
	//
	//	Application context: holds all informations like output width & height,
	//	windows instance, ....
	//
	// ============================================================================
	struct AppContext
	{
		uint32_t	width;
		uint32_t	height;
		AppHandle	appHandle;	
	};

	// ============================================================================
	//
	//
	//
	// ============================================================================
	class Application
	{
	public:

		Application( const AppContext & context );
		virtual ~Application( );

		void				Run( );
		WindowHandle		GetWindowHandle( ) const { return m_hWnd; }
		WindowHandle		GetDrawingWindow( ) const { return m_drawingWnd; }

		const KeyState &	GetKeyState( KeyCode key ) const;

		const MousePos &	GetMousePos( ) const { return m_mousePos; }
		const MousePos &	GetMousePosDelta( ) const { return m_mousePosDelta; }

	protected:

		//
		virtual void	FrameStart( ) { };

		// dt is the delta time between the previous frame and the current frame in second
		virtual void	FrameUpdate( const float dt ) = 0;

		// frameDuration is the time taken to process the current frame in second
		virtual void	FrameEnd( const float frameDuration ) { };

		void			OnKeyDown( KeyCode key );
		void			OnKeyUp( KeyCode key );

		void			OnMouseMove( const MousePos & pos );

	private:
		Application( ) = delete;
		Application operator = ( const Application & other ) = delete;

		// To be implemented for each platform
		void			InitPlatform( const AppContext & context );
		void			TermPlatform( );
		bool			UpdatePlatform();

		AppHandle		m_hApp;
		WindowHandle	m_hWnd;
		WindowHandle	m_drawingWnd;	// On some system, we have to create a child window for m_hWnd to be able to draw something
		
		uint8_t			m_keyPressed[ (size_t)KeyCode::kCount ];
		KeyState		m_keyState[ (size_t)KeyCode::kCount ];
		MousePos		m_mousePos;
		MousePos		m_mousePosDelta;

		#if defined( SRT_PLATFORM_WINDOWS )
			static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
		#endif
		
		#if defined( SRT_PLATFORM_LINUX )
			static gboolean GTKOnKeyPressed( GtkEventControllerKey * keyCtl, guint keyVal, guint keyCode, GdkModifierType state, gpointer userData ); 
			static gboolean GTKOnKeyReleased( GtkEventControllerKey * keyCtl, guint keyVal, guint keyCode, GdkModifierType state, gpointer userData );
			static void GTKOnMouseMove( GtkEventControllerMotion * self, double x, double y, gpointer userData );
			static void GTKOnLMouseButtonUp( GtkGestureClick * self, gint pressCount, gdouble x, gdouble y, gpointer userData );
			static void GTKOnLMouseButtonDown( GtkGestureClick * self, gint pressCount, gdouble x, gdouble y, gpointer userData );
			static void GTKOnRMouseButtonUp( GtkGestureClick * self, gint pressCount, gdouble x, gdouble y, gpointer userData );
			static void GTKOnRMouseButtonDown( GtkGestureClick * self, gint pressCount, gdouble x, gdouble y, gpointer userData );
			static void GTKOnMMouseButtonUp( GtkGestureClick * self, gint pressCount, gdouble x, gdouble y, gpointer userData );
			static void GTKOnMMouseButtonDown( GtkGestureClick * self, gint pressCount, gdouble x, gdouble y, gpointer userData );
		#endif
	};
}
#endif
