#include <raylib.h>
#include <gameMain.h>
#include <iostream>
#include <fstream>
#include <asserts.h>
#include <vector>
#include <randomStuff.h>
#include <imgui.h>
struct GameData 
{
	int w = 128;
	int h = 128;
	std::vector<float> map;
	Camera2D camera;
}gameData;


bool initGame() {
	std::ranlux24_base rng(std::random_device{}());
	gameData.map.resize(gameData.w * gameData.h);
	for (int y=0; y<gameData.h; y++)
	{
		for (int x=0; x<gameData.w; x++)
		{
			// float v = getRandomFloat(rng, 0, 1);
			int v = getRandomInt(rng, 0, 1);
			gameData.map[x + y * gameData.w] = v;
		}
	}
	gameData.camera.target = {gameData.h*0.5f,gameData.h*0.5f};
	gameData.camera.rotation = 0.f;
	gameData.camera.zoom = 3.0f;
	return true;
}

bool updateGame()
{
	float deltaTime = GetFrameTime();
	if (deltaTime > 1.f / 5) {deltaTime = 1/5.f; }
	gameData.camera.offset = {
		GetScreenWidth()/2.0f, GetScreenHeight()/2.0f
	};
	ClearBackground({75, 75, 150, 255});
	BeginMode2D(gameData.camera);
#pragma region debugPannel
	ImGui::SetNextWindowBgAlpha(0.35f);
	ImGui::Begin("Debug Pannel");
	
	ImGui::SliderFloat("Zoom", &gameData.camera.zoom, 0.f, 8.f);
	ImGui::End();

#pragma endregion	
	for (int y=0; y<gameData.h; y++)
	{
		for (int x=0; x<gameData.w; x++)
		{
			
			float value = gameData.map[x + y * gameData.w];
			Color color = lerpColor(BLACK, WHITE, value);
			int pixelSize = 4;

			DrawRectangle(x, y, pixelSize, pixelSize, color);
			// DrawPixel(
			// 	x, y, color
			// );
		}
	}
	EndMode2D();
	return true;
}

bool closeGame()
{
	std::ofstream f(RESOURCES_PATH "f.txt");
	f << "\nCLOSED\n";
	f.close();
	return true;
}

Color lerpColor(Color a, Color b, float t)
{
    return Color{
        (unsigned char)(a.r + (b.r - a.r) * t),
        (unsigned char)(a.g + (b.g - a.g) * t),
        (unsigned char)(a.b + (b.b - a.b) * t),
        (unsigned char)(a.a + (b.a - a.a) * t)
    };
}