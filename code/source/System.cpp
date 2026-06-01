#include "System.hpp"
#include <Hall/Hall.h>
#include "Time.hpp"
#include "Data.hpp"
#include <iostream>

#include <cassert>

namespace Halib::System
{
	static float time1;

	void Init()
	{
		Time::Init();

		time1 = Time::GetTimeSinceStartup();
	}

	void FinishFrame()
	{
		//In case the GPU is still rendering something, wait until it finished
		while(Hall::GetIsGPUBusy());

		//Wait until VSync is happening
		bool isVsync = Hall::GetVSync();
		bool newIsVsync = Hall::GetVSync();
		while(!(!isVsync && newIsVsync))
		{
			isVsync = newIsVsync;
			newIsVsync = Hall::GetVSync();
		}

		//Swap the frame buffers
		Hall::SetCommandSwapBuffers();

		//Wait until the target frame time has been reached. target frame time = 1 / framerate
		float time2 = Time::GetTimeSinceStartup();
		while (time2 - time1 < Time::GetTargetTimePerFrame()) { time2 = Time::GetTimeSinceStartup(); }

		Time::SetDeltaTime(time2 - time1);
		time1 = time2;
	}

	void ShowCoolTitle(std::shared_ptr<Data::Image> image, short x, short y)
	{
		std::unique_ptr<Hall::Color[]> data = std::make_unique<Hall::Color[]>(image->width * image->height);
		for(int i = 0; i < image->width * image->height; i++)
			data.get()[i] = image->GetData()[i];
		
		std::shared_ptr<Data::Image> titleScreen = std::make_shared<Data::Image>();
		titleScreen->width = image->width;
		titleScreen->height = image->height;
		titleScreen->SetData(std::move(data));

		std::cout << "CoolTitle started" << std::endl;
		float timer = 3.0f;
		float time = 0.7f;
		int counter = 0;

		while(!Hall::ShouldClose() && counter < 5)
		{
			timer -= Time::GetDeltaTime();

			if(timer <= 0)
			{
				//Darken each pixel
				Hall::Color* color = titleScreen->GetData();
				for (; color < (titleScreen->GetData() + titleScreen->width * titleScreen->height); color++)
				{
					*color = Data::SetRed(*color, Data::GetRed(*color) / 2);
					*color = Data::SetGreen(*color, Data::GetGreen(*color) / 2);
					*color = Data::SetBlue(*color, Data::GetBlue(*color) / 2);
				}

				timer = time;
				counter++;
			}

			//RENDER CODE
			System::Clear(1);
			System::Render(titleScreen, x, y);
			//RENDER CODE END
			System::FinishFrame();
		}

		std::cout << "CoolTitle finished" << std::endl;
	}

	void Render(const std::shared_ptr<Data::Image> image, short x, short y)
	{
		Hall::Color* data = (Hall::Color*)image->GetData();

		//Wait until GPU is available
		while (Hall::GetIsGPUBusy())
		;

		Hall::SetImage(data, image->width, image->height);
		Hall::SetColorTable(Hall::CTType::NONE);
        Hall::SetColorSource(Hall::MEMORY);
	    Hall::SetExcerpt(0,0, image->width, image->height);
	    Hall::SetScale(1, 1);
	    Hall::SetFlip(false, false);
	    Hall::SetScreenPosition(x, y);
	    Hall::Draw();
	}
	
	void Render(const std::shared_ptr<Data::Image> image, short x, short y, bool flipX, bool flipY)
	{
		Hall::Color* data = (Hall::Color*)image->GetData();

		//Wait until GPU is available
		while (Hall::GetIsGPUBusy())
			;

		Hall::SetImage(data, image->width, image->height);
		Hall::SetColorTable(Hall::CTType::NONE);
		Hall::SetColorSource(Hall::MEMORY);
		Hall::SetExcerpt(0, 0, image->width, image->height);
		Hall::SetScale(1, 1);
		Hall::SetFlip(flipX, flipY);
		Hall::SetScreenPosition(x, y);
		Hall::Draw();
	}

	void RenderDum(short x, short y) {
		//Wait until GPU is available
		while (Hall::GetIsGPUBusy())
			;

		Hall::Color tbl[4] = { 0xF801, 0x07C1, 0x003F, 0x0000 };
		uint16_t img[1] = { 0xAAAA };

		Hall::SetColorTable(Hall::CTType::BIT_1, tbl);
		Hall::SetImage((Hall::IndexContainer*)img, 4, 4);
		Hall::SetExcerpt(0, 0, 4, 4);
		Hall::SetFlip(false, false);
		Hall::SetScreenPosition(x, y);
		Hall::Draw();
	}

	void Render(const std::shared_ptr<Data::Image> image, short x, short y, short w, short h)
	{
		Hall::Color* data = (Hall::Color*)image->GetData();

		//Wait until GPU is available
		while (Hall::GetIsGPUBusy())
			;

		Hall::SetImage(data, image->width, image->height);
		Hall::SetColorTable(Hall::CTType::NONE);
		Hall::SetColorSource(Hall::MEMORY);
		Hall::SetExcerpt(0, 0, w, h);
		Hall::SetScale(-2, 4);
		Hall::SetFlip(false, false);
		Hall::SetScreenPosition(x, y);
		Hall::Draw();
	}

	void Clear(Hall::Color color)
	{
		while (Hall::GetIsGPUBusy())
		;

		Hall::SetScale(1, 1);
		Hall::SetFlip(false, false);
		Hall::SetColor(color);
		Hall::SetColorTable(Hall::NONE);
		Hall::SetColorSource(Hall::COLOR);
		Hall::SetShape(Hall::RECTANGLE);
		Hall::SetRectangle(0, 0, Hall::SCREEN_WIDTH, Hall::SCREEN_HEIGHT);

		Hall::Draw();
	}

} // namespace Halib::System
