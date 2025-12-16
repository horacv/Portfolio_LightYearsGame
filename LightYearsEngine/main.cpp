#include "framework/Application.h"

using namespace ly;

extern Application* GetApplication();

// The program's entry point (main function)
int main()
{
	if (Application* application = GetApplication())
	{
	    application->Run();
	    delete application;
	}
	return 0;
}