#include <raylib.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

// --- CONSTANTS ------------>

#define WIDTH 900
#define HEIGHT 600

#define INITIAL_INTERVAL 0.1f
#define INTERVAL_STEP 0.05f

#define CELL_SIZE 20

#define ROWS ((HEIGHT) / (CELL_SIZE))
#define COLS ((WIDTH) / (CELL_SIZE))
#define NCELLS ((ROWS) * (COLS))
#define NBYTES ((ROWS) * (COLS) * sizeof(bool))

// --- PROTOTYPES ------------>

void HandleError(void *, const char *);
int CountNeighbors(const bool *, int, int);

void Reset(bool *, bool *);
void InitGrid(bool **, bool **);
void NextGeneration(const bool *current, bool *next);
void Draw(const bool *current);

// --- ENTRY POINT ------------>

int main(void)
{
	InitWindow(WIDTH, HEIGHT, "Game of Life");
	SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));

	SetRandomSeed(time(NULL));

	bool *current, *next;
	InitGrid(&current, &next);

	float timeSinceLast = 0.0f;
	float interval = INITIAL_INTERVAL;
	bool paused = false;

	while (!WindowShouldClose())
	{
		Draw(current);

		if (IsKeyPressed(KEY_SPACE))
			paused = !paused;

		if (IsKeyPressed(KEY_R))
		{
			Reset(current, next);
			interval = INITIAL_INTERVAL;
		}

		if (IsKeyPressed(KEY_RIGHT) && interval > INTERVAL_STEP)
			interval -= INTERVAL_STEP;
		if (IsKeyPressed(KEY_LEFT))
			interval += INTERVAL_STEP;

		if (paused)
		{
			SetMouseCursor(MOUSE_CURSOR_CROSSHAIR);
			if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
			{
				int col = GetMouseX() / CELL_SIZE;
				int row = GetMouseY() / CELL_SIZE;
				if (col >= 0 && col < COLS && row >= 0 && row < ROWS)
					current[row * COLS + col] = true;
			}
			if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
			{
				int col = GetMouseX() / CELL_SIZE;
				int row = GetMouseY() / CELL_SIZE;
				if (col >= 0 && col < COLS && row >= 0 && row < ROWS)
					current[row * COLS + col] = false;
			}
		}
		else
			SetMouseCursor(MOUSE_CURSOR_NOT_ALLOWED);

		timeSinceLast += GetFrameTime();
		if (timeSinceLast >= interval && !paused)
		{
			NextGeneration(current, next);
			bool *temp = current;
			current = next;
			next = temp;
			timeSinceLast = 0.0f;
		}
	}

	free(current);
	free(next);

	CloseWindow();

	return EXIT_SUCCESS;
}

// --- IMPLEMENTATIONS ------------>

void HandleError(void *ptr, const char *errmsg)
{
	if (!ptr)
	{
		fprintf(stderr, "%s", errmsg);
		exit(EXIT_FAILURE);
	}
	return;
}

int CountNeighbors(const bool *grid, int row, int col)
{
	int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
	int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

	int nr, nc;
	int count = 0;

	for (int i = 0; i < 8; i++)
	{
		nr = row + dr[i];
		nc = col + dc[i];

		if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS)
			continue;

		if (grid[nr * COLS + nc])
			count++;
	}

	return count;
}

void Reset(bool *current, bool *next)
{
	for (int i = 0; i < NCELLS; i++)
		current[i] = GetRandomValue(0, 1);

	memset(next, 0, NBYTES);
}

void InitGrid(bool **current, bool **next)
{
	*current = malloc(NBYTES);
	*next = malloc(NBYTES);

	HandleError(*current, "Failed to allocate 'current'");
	HandleError(*next, "Failed to allocate 'next'");

	Reset(*current, *next);
	return;
}

void NextGeneration(const bool *current, bool *next)
{
	for (int r = 0; r < ROWS; r++)
	{
		for (int c = 0; c < COLS; c++)
		{
			int idx = r * COLS + c;
			int neighbors = CountNeighbors(current, r, c);

			if (current[idx])
				next[idx] = (neighbors == 2 || neighbors == 3);
			else
				next[idx] = (neighbors == 3);
		}
	}
}

void Draw(const bool *current)
{
	BeginDrawing();

	ClearBackground(BLACK);

	for (int r = 0; r < ROWS; r++)
	{
		for (int c = 0; c < COLS; c++)
		{
			if (current[r * COLS + c])
				DrawRectangle(c * CELL_SIZE, r * CELL_SIZE, CELL_SIZE, CELL_SIZE, RAYWHITE);
		}
	}

	for (int c = 0; c <= COLS; c++)
	{
		int x = c * CELL_SIZE;
		DrawLine(x, 0, x, HEIGHT, GRAY);
	}

	for (int r = 0; r <= ROWS; r++)
	{
		int y = r * CELL_SIZE;
		DrawLine(0, y, WIDTH, y, GRAY);
	}

	DrawFPS(10, 10);

	EndDrawing();
}
