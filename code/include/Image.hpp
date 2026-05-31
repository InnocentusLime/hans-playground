#pragma once
#include <Hall/Hall.h>
#include <memory>

namespace Halib::Data
{
	struct Image;
}


namespace Halib::System
{
	void Render(const std::shared_ptr<Data::Image> image, short x, short y);
}

namespace Halib::Data
{
	/// @brief A datatype that holds an R5G5B5A1 image
	struct Image
	{
		friend void Halib::System::Render(const std::shared_ptr<Data::Image> image, short x, short y);

		short width; //Image width in pixels
		short height; //Image height in pixels
		
		/// @brief 
		/// @return A raw pointer to the underlying raw image data.
		Hall::Color* GetData();
		
		/// @brief Replaces the data of the image. In case the new data has a different size, "width" and "height" also need to be adapted manually
		void SetData(std::unique_ptr<Hall::Color[]> data);
		
	private:
		std::unique_ptr<Hall::Color[]> data;
	};
} // namespace Halib::Data
