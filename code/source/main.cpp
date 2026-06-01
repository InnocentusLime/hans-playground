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

	int i = 0;
	Hall::Color tbl[12] = { 
		0xF801, 0x07C1, 0x003F, 0x0000,
		0x003F, 0xF801, 0x07C1, 0x0000,
		0x07C1, 0x003F, 0xF801, 0x0000,
	};

	// 16 x 16 image. 2-bit indicies.
	// 16 x 2 in 16 bit
	Hall::IndexContainer img[16] = {
		0x00000000,
		0x003D5400,
		0x00F55500,
		0x00F5A500,

		0x03D75940,
		0x03D75940,
		0x03D75940,
		0x03D75940,
		0x03D75940,
		0x03D75940,
		0x03D75940,
		0x03D75940,

		0x00F5F500,
		0x00F55500,
		0x003D5400,
		0x00000000,
	};


	float dt = 0.0;
	while(!Hall::ShouldClose())
	{
		//RENDER CODE
		System::Clear(Data::CreateColor(0, 0, 0, 1));
		System::Render(image, 140, 60, (short)100, (short)100);
		System::Render(image, 140+140, 60, true, false);
		System::Render(image, 140 + 140, 60 + 140, true, true);
		System::Render(image, 140, 60 + 140, false, true);

		dt += Time::GetDeltaTime();
		if (dt >= 0.5) {
			i = (i + 1) % 3;
			dt -= 0.5;
		}
		Hall::SetColorTable(Hall::CTType::BIT_2, tbl + (i * 4));
		Hall::SetImage(img, 16, 16);
		Hall::SetExcerpt(0, 0, 16, 16);
		Hall::SetFlip(false, false);
		Hall::SetScreenPosition(32, 32);
		Hall::SetScale(1, 1);
		Hall::Draw();

		//RENDER CODE END
		System::FinishFrame();
	}
	
	return 0;
}