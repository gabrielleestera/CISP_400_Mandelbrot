
#include <SFML/Graphics.hpp>
#include <iostream>
#include "ComplexPlane.h"

using namespace sf;
using namespace std;

int main() {
	int pixelWidth = VideoMode::getDesktopMode().width;
	int pixelHeight = VideoMode::getDesktopMode().height;

	VideoMode vm(pixelWidth, pixelHeight);
	RenderWindow window(vm, "Rainbow Screen", Style::Default);
	ComplexPlane plane(pixelWidth, pixelHeight);

	Font font;
	font.loadFromFile("LongTime.tff"); 
	Text text;
	text.setFont(font);
	text.setCharacterSize(25);
	text.setFillColor(Color::White);

	while (window.isOpen()) {
		///Input
		Event event;
		while (window.pollEvent(event)) {
			if (event.type == Event::Closed) {
				window.close();
			}
			if (event.type == sf::Event::MouseButtonPressed) {
				if (event.mouseButton.button == sf::Mouse::Left) {
					plane.zoomIn();
					plane.setCenter(Vector2i(event.mouseButton.x, event.mouseButton.y));
				}
				if (event.mouseButton.button == sf::Mouse::Right) {
					plane.zoomOut();
					plane.setCenter(Vector2i(event.mouseButton.x, event.mouseButton.y));
				}
			}
			if (event.type == sf::Event::MouseMoved) {
				plane.setMouseLocation(Vector2i(event.mouseButton.x, event.mouseButton.y));
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape)) {
			window.close();
		}

		///Update
		plane.updateRender();
		plane.loadText(text);
			
		///Draw
		window.clear();
		window.draw(plane);
		window.draw(text);
		window.display();
	}
}
