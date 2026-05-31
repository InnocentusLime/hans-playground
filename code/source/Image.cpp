#include "Image.hpp"

namespace Halib::Data
{
	Hall::Color* Image::GetData()
	{
		return data.get();
	}

	void Image::SetData(std::unique_ptr<Hall::Color[]> data)
	{
		this->data = std::move(data);
	}
} // namespace Halib::Data
