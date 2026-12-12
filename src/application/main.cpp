#include <iostream>
#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Text.hpp"
#include "SFML/Window/Keyboard.hpp"
#include "rendering/common/PixelBuffer.h"
#include "rendering/raytracing/Render.h"

constexpr auto font_path = "../../src/assets/fonts/Open_Sans/OpenSans-VariableFont_wdth,wght.ttf";
constexpr int window_width = 1920;
constexpr int window_height = 1080;

int main()
{
    // Setup the SFML window
    sf::RenderWindow window = sf::RenderWindow{{window_width, window_height}, "FatRayTracer"};

    sf::Vector2u size = window.getSize();
    std::cout << size.x << size.y << std::endl;

    // Select a font for the debug text
    sf::Font font;
    font.loadFromFile(font_path);

    // FPS Counter text element
    sf::Text fpsCounter;
    fpsCounter.setFont(font);
    fpsCounter.setCharacterSize(24);
    fpsCounter.setFillColor(sf::Color::Red);

    //int width = window_width;
    //int height = window_height;

    // Create a pixel buffer
    PixelBuffer pixelBuffer(window_width, window_height);

    // Create an SFML texture to display the pixel buffer
    sf::Texture texture;
    texture.create(window_width, window_height);

    // Variables to convert the pixelBuffer in a format accepted from SFML

    // SFML Color vector
    std::vector<sf::Color> pixels_sfml;
    pixels_sfml.resize(window_width * window_height);

    // Temp color vector
    std::vector<Color> pixels;
    pixels.resize(window);

     // Camera settings
    sf::Text CameraText;
    CameraText.setFont(font);
    CameraText.setCharacterSize(24);
    CameraText.setFillColor(sf::Color::Red);
    CameraText.setPosition(sf::Vector2f(10, 10));
    CameraText.setString("Press 'A' to start the render");

    // Create a list of rendering threads
    std::vector<std::future<void>> renderingThreads;
    int numThreads = std::thread::hardware_concurrency();

    // Print stuff before starting the render
    std::cout << "Number of concurrent threads supported: " << std::thread::hardware_concurrency() << "(" << numThreads
              << " used)" << std::endl;
    std::chrono::time_point<std::chrono::high_resolution_clock> start;
    std::chrono::time_point<std::chrono::high_resolution_clock> stop;
    sf::Sprite sprite(texture);

    // Rendering settings
    int averages{10};
    int maxReflections{5};
    float antialiasing{1e-4f};

    // Create render object

    // Create render queue

    bool rendering = false;
    bool renderFinished = false;

    // Main rendering loop
    while (window.isOpen()) {
        // Handle key presses
        for (auto event = sf::Event{}; window.pollEvent(event);) {
            if (event.type == sf::Event::Closed) {
                window.close();
            } else if (event.type == sf::Event::KeyPressed) {
                //'A' key
                if (event.key.code == sf::Keyboard::A) {
                    // Start rendering
                    if (!rendering) {
                        int divs{20};

                        rendering = true;
                        CameraText.setString("Rendering...");
                        pixelBuffer.clearBuffer();

                        renderer.createRenderQueue(divs, RenderQueueType::Spiral); // or RenderQueueType::Grid
                        start = std::chrono::high_resolution_clock::now();
                    }
                }

                //'C' key
                if (event.key.code == sf::Keyboard::C) {
                    rendering = false;
                    CameraText.setString("Stopping...");
                }
                if (event.key.code == sf::Keyboard::Escape ||
                    ((event.key.control && event.key.code == sf::Keyboard::C))) {
                    window.close();
                }
            }
        }

        // Rendering part
        window.clear();

        if (rendering) {
            // Update the rendering threads
            rendering = renderer.renderLoop(pixelBuffer, numThreads * 2);
            if (!rendering) {
                renderFinished = true;
                stop = std::chrono::high_resolution_clock::now();
            }
        }

        // Convert the pixel buffer to SFML TODO move to a function/Class/method/somethingthatisnotfullyhere
        pixels = pixelBuffer.getPixels(); // Get the colors
        for (unsigned int y = 0; y < windowHeight; y++) {
            for (unsigned int x = 0; x < windowWidth; x++) {
                Color pixel = pixels[y * windowWidth + x];

                // Apply Gamma correction
                float r = std::sqrt(pixel.r) * 255;
                float g = std::sqrt(pixel.g) * 255;
                float b = std::sqrt(pixel.b) * 255;

                // Cast to Uint8
                pixels_sfml[y * windowWidth + x] = sf::Color(static_cast<unsigned char>(std::min(std::max(r, 0.f), 255.f)),
                                                       static_cast<unsigned char>(std::min(std::max(g, 0.f), 255.f)),
                                                       static_cast<unsigned char>(std::min(std::max(b, 0.f), 255.f)));
            }
        }

        // Update the texture with the pixel buffer data
        texture.update(reinterpret_cast<const sf::Uint8 *>(pixels_sfml.data()));

        // Draw the sprite containing the texture
        window.draw(sprite);

        if (renderFinished) {
            // rendering finished
            renderFinished = false;
            auto stop = std::chrono::high_resolution_clock::now();
            CameraText.setString(
                    "rendering finished in " +
                    std::to_string(std::chrono::duration_cast<std::chrono::milliseconds>(stop - start).count()) +
                    "ms!");
        }

        window.draw(CameraText);
        window.display();
    }

    //draw_suzanne(width, height, );
}
