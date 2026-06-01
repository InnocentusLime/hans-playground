# pragma once
#include <memory>
#include "Image.hpp"

namespace Halib::System
{
	void Init();
	void FinishFrame();

	/// @brief Shows the given image and fades it into dark over the span of 5.8 s
	void ShowCoolTitle(std::shared_ptr<Data::Image> image, short x, short y);

	/// @brief Renders an image at the given position. Origin is top left
	void Render(const std::shared_ptr<Data::Image> image, short x, short y);
	void Render(const std::shared_ptr<Data::Image> image, short x, short y, bool flipX, bool flipY);
	void Render(const std::shared_ptr<Data::Image> image, short x, short y, short subW, short subH);
	void RenderDum(short x, short y);

	/// @brief Sets the whole screen to the given color
	void Clear(Hall::Color color);

} // namespace Halib::System
