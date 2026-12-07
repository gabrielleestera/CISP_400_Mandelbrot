#include "ComplexPlane.h"
#include <sstream>
#include <cmath>

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight) 
{
	m_pixel_size = { pixelWidth, pixelHeight };
	m_aspectRatio = pixelWidth / pixelHeight;
	m_plane_center = { 0.0, 0.0 };
	m_plane_size = { BASE_WIDTH, BASE_HEIGHT * m_aspectRatio };
	m_zoomCount = 0;
	m_State = State::CALCULATING;
	m_vArray.setPrimitiveType(Points);
	m_vArray.resize(static_cast<size_t>(pixelWidth) * pixelHeight);
}

void ComplexPlane::draw(RenderTarget& target, RenderStates states) const
{
	target.draw(m_vArray);
}

void ComplexPlane::updateRender()
{
	if (m_State == State::CALCULATING)
	{
		for (int i = 0; i < m_pixel_size.y; i++)
		{
			for (int j = 0; j < m_pixel_size.x; j++)
			{
				m_vArray[j + i * m_pixel_size.x].position = { (float)j,(float)i };
				Vector2f coords = ComplexPlane::mapPixelToCoords({ j, i });
				size_t iterations = ComplexPlane::countIterations(coords);
				Uint8 r, g, b;
				ComplexPlane::iterationsToRGB(iterations, r, g, b);
				m_vArray[j + i * m_pixel_size.x].color = { r, g, b };

			}
		}
		m_State = State::DISPLAYING;
	}
}

void ComplexPlane::zoomIn()
{
	m_zoomCount++;
	float x = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
	float y = BASE_HEIGHT * pow(BASE_ZOOM, m_zoomCount) * m_aspectRatio;
	m_plane_size = { x, y };
	m_State = State::CALCULATING;

}
void ComplexPlane::zoomOut()
{
	m_zoomCount--;
	float x = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
	float y = BASE_HEIGHT * pow(BASE_ZOOM, m_zoomCount) * m_aspectRatio;
	m_plane_size = { x, y };
	m_State = State::CALCULATING;
}

void ComplexPlane::setCenter(Vector2i mousePixel)
{
	Vector2f coords = ComplexPlane::mapPixelToCoords(mousePixel);
	m_plane_center = coords;
	m_State = State::CALCULATING;
}

void ComplexPlane::setMouseLocation(Vector2i mousePixel)
{
	Vector2f coords = ComplexPlane::mapPixelToCoords(mousePixel);
	m_mouseLocation = coords;
}

void ComplexPlane::loadText(Text& text)
{
	stringstream dt; //display text
	dt << "Mandelbrot Set" << endl;
	dt << "Center: (" << m_plane_center.x << ", " << m_plane_center.y << ")" << endl;
	dt << "Cursor: (" << m_mouseLocation.x << ", " << m_mouseLocation.y << ")" << endl;
	dt << "Left-click to Zoom in" << endl;
	dt << "Right-click to Zoom out" << endl;
	text.setString(dt.str());
}

size_t ComplexPlane::countIterations(Vector2f coord)
{
	size_t count = 0;
	Vector2f z = coord;
	while (count < MAX_ITER && (z.x * z.x + z.y * z.y) < 4.0f)
	{
		float x = z.x * z.x - z.y * z.y + coord.x;
		float y = 2.0 * z.x * z.y + coord.y;
		z = { x, y };
		count++;
	}
	return count;
}

void ComplexPlane::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b)
{

	if (count >= MAX_ITER)
	{
		r = 0;
		g = 0;
		b = 0;
		return;
	}

	size_t regionSize = MAX_ITER / 5;
	if (regionSize == 0) regionSize = 1;

	size_t region = count / regionSize;
	Uint8 offset = static_cast<Uint8>((count % regionSize) * 255 / regionSize);

	switch (region)
	{
	case 0: // Purple to Blue
		r = 255 - offset;
		g = 0;
		b = 255;
		break;
	case 1: // Blue to Turquoise
		r = 0;
		g = offset;
		b = 255;
		break;
	case 2: // Turquoise to Green
		r = 0;
		g = 255;
		b = 255 - offset;
		break;
	case 3: // Green to Yellow
		r = offset;
		g = 255;
		b = 0;
		break;
	default: // Yellow to Red (Region 4+)
		r = 255;
		g = 255 - offset;
		b = 0;
		break;
	}
}

Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel)
{
	float x = m_plane_center.x - m_plane_size.x / 2.0f + (static_cast<float>(mousePixel.x) / m_pixel_size.x) * m_plane_size.x;
	float y = m_plane_center.y - m_plane_size.y / 2.0f + (static_cast<float>(mousePixel.y) / m_pixel_size.y) * m_plane_size.y;
	return { x, y };
}
