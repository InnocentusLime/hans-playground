#include <Hall/Hall.h>
#include <memory>
#include <iostream>
#include <filesystem>
#include "Time.hpp"
#include "System.hpp"
#include "Data.hpp"

using namespace Halib;
#ifdef DESKTOP
int main(int argc, char *argv[])
{
	if(argc >= 1)
	{
		std::filesystem::path exeDir = std::filesystem::path(argv[0]).parent_path();
		if(std::filesystem::exists(exeDir / "assets"))
			std::filesystem::current_path(exeDir);
	}
#else
int main() 
{
#endif
	Hall::Init();
	System::Init();
	Time::SetTargetFramerate(60);

	auto image = Data::LoadImage("assets/byterLogo.bmp");
	
	//System::ShowCoolTitle(image, 140, 60);

	while(!Hall::ShouldClose())
	{
		//RENDER CODE
		System::Clear(Data::CreateColor(0, 0, 0, 1));
		System::Render(image, 140, 60, (short)100, (short)100);
		System::Render(image, 140+140, 60, true, false);
		System::Render(image, 140 + 140, 60 + 140, true, true);
		System::Render(image, 140, 60 + 140, false, true);
		//RENDER CODE END

		std::cout << Halib::Time::GetDeltaTime() << std::endl;
		System::FinishFrame();
	}
	
	return 0;
}