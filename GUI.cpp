#include "Main.h"

GUI g_GUI;

bool GUI::ShouldDisableInput()
{
	if (bMouse)
	{
		if (GetAsyncKeyState(VK_LBUTTON)) return true;
		else if (GetAsyncKeyState(VK_RBUTTON)) return true;
		else return false;
	}
	else return false;
}

void GUI::Slider(int column, bool active, int width, int min, int max, int &value, const char* name)
{
	itemheight[column] += 16;

	int x = columns[column] + 12;

	g_Drawing.MenuStringNormal(false, true, columns[column] + (tabs[3].w / 2) + tabs[2].w - ((column) ? 47 : 43), itemheight[column] + 7, Color(255, 255, 255, 200), /*%s: %i*/XorStr<0x31, 7, 0x92B43402>("\x14\x41\x09\x14\x10\x5F" + 0x92B43402).s, name, value);

	width += (column) ? 10 : 11;

	int barheight = 9;

	if (value > max) value = max;
	if (value < min) value = min;

	if (active)
	{
		if (g_Stuff.Mouse.Hold(x - 3, itemheight[column], width + 6, 16))
		{
			value = (mouse_x - x) * (max - min) / width;
			if (value > max) value = max;
			if (value < min) value = min;
		}
	}

	int valueX = x + ((value - min) * width / (max - min));
	int val = valueX - x;

	int y = itemheight[column] + 3;

	for (int i = 0; i <= barheight - 1; i++)
	{
		Color c = Color(80 - (i * 2), 80 - (i * 2), 80 - (i * 2), 255);
		g_Drawing.FilledRect(x, y + i, width, 1, c);
	}

	g_Drawing.GradientHorizontal(x + 3, y + 3, val - 6, barheight - 6, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 192);

	g_Drawing.OutlinedRect(x, y, width, barheight, Color(51, 51, 51, 255));
	g_Drawing.FilledRect(x, y, width - 1, 1, Color(91, 91, 91, 255));
	g_Drawing.FilledRect(x, y, 1, barheight - 1, Color(91, 91, 91, 255));

	itemscount++;
}

void GUI::Slider(int column, bool active, int width, int min, int max, int &value, const char* name, const char* add)
{
	itemheight[column] += 16;

	int x = columns[column] + 12;

	std::string str;
	str = "%s: %i";
	str += add;

	g_Drawing.MenuStringNormal(false, true, columns[column] + (tabs[3].w / 2) + tabs[2].w - ((column) ? 47 : 43), itemheight[column] + 7, Color(255, 255, 255, 200), str.c_str(), name, value);

	width += (column) ? 10 : 11;

	int barheight = 9;

	if (value > max) value = max;
	if (value < min) value = min;

	if (active)
	{
		if (g_Stuff.Mouse.Hold(x - 3, itemheight[column], width + 6, 16))
		{
			value = (mouse_x - x) * (max - min) / width;
			if (value > max) value = max;
			if (value < min) value = min;
		}
	}

	int valueX = x + ((value - min) * width / (max - min));
	int val = valueX - x;

	int y = itemheight[column] + 3;

	for (int i = 0; i <= barheight - 1; i++)
	{
		Color c = Color(80 - (i * 2), 80 - (i * 2), 80 - (i * 2), 255);
		g_Drawing.FilledRect(x, y + i, width, 1, c);
	}

	g_Drawing.GradientHorizontal(x + 3, y + 3, val - 6, barheight - 6, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 192);

	g_Drawing.OutlinedRect(x, y, width, barheight, Color(51, 51, 51, 255));
	g_Drawing.FilledRect(x, y, width - 1, 1, Color(91, 91, 91, 255));
	g_Drawing.FilledRect(x, y, 1, barheight - 1, Color(91, 91, 91, 255));

	itemscount++;
}

void GUI::Slider(int column, bool active, int width, float min, float max, float &value, const char* name)
{
	itemheight[column] += 16;

	int x = columns[column] + (tabs[3].w / 2) - ((column) ? 40 : 36);

	g_Drawing.MenuStringNormal(false, true, columns[column] + (tabs[3].w / 2) + tabs[2].w - ((column) ? 47 : 43), itemheight[column] + 7, Color(255, 255, 255, 200), "%s: %.2f", name, value);

	width += (column) ? 10 : 11;

	int barheight = 9;

	if (value > max) value = max;
	if (value < min) value = min;

	if (active)
	{
		if (g_Stuff.Mouse.Hold(x - 3, itemheight[column], width + 6, 16))
		{
			value = (mouse_x - x) * (max - min) / width;
			if (value > max) value = max;
			if (value < min) value = min;
		}
	}

	int valueX = x + ((value - min) * width / (max - min));
	int val = valueX - x;

	int y = itemheight[column] + 3;

	for (int i = 0; i <= barheight - 1; i++)
	{
		Color c = Color(80 - (i * 2), 80 - (i * 2), 80 - (i * 2), 255);
		g_Drawing.FilledRect(x, y + i, width, 1, c);
	}

	g_Drawing.GradientHorizontal(x + 3, y + 3, val - 6, barheight - 6, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 192);

	g_Drawing.OutlinedRect(x, y, width, barheight, Color(51, 51, 51, 255));
	g_Drawing.FilledRect(x, y, width - 1, 1, Color(91, 91, 91, 255));
	g_Drawing.FilledRect(x, y, 1, barheight - 1, Color(91, 91, 91, 255));

	itemscount++;
}

void GUI::Slider(int column, bool active, int width, float min, float max, float &value, const char* name, const char* add)
{
	itemheight[column] += 16;

	int x = columns[column] + (tabs[3].w / 2) - ((column) ? 40 : 36);

	std::string str;
	str = "%s: %.1f";
	str += add;

	g_Drawing.MenuStringNormal(false, true, columns[column] + (tabs[3].w / 2) + tabs[2].w - ((column) ? 47 : 43), itemheight[column] + 7, Color(255, 255, 255, 200), str.c_str(), name, value);

	width += (column) ? 10 : 11;

	int barheight = 9;

	if (value > max) value = max;
	if (value < min) value = min;

	if (active)
	{
		if (g_Stuff.Mouse.Hold(x - 3, itemheight[column], width + 6, 16))
		{
			value = (mouse_x - x) * (max - min) / width;
			if (value > max) value = max;
			if (value < min) value = min;
		}
	}

	int valueX = x + ((value - min) * width / (max - min));
	int val = valueX - x;

	int y = itemheight[column] + 3;

	for (int i = 0; i <= barheight - 1; i++)
	{
		Color c = Color(80 - (i * 2), 80 - (i * 2), 80 - (i * 2), 255);
		g_Drawing.FilledRect(x, y + i, width, 1, c);
	}

	g_Drawing.GradientHorizontal(x + 3, y + 3, val - 6, barheight - 6, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 192);

	g_Drawing.OutlinedRect(x, y, width, barheight, Color(51, 51, 51, 255));
	g_Drawing.FilledRect(x, y, width - 1, 1, Color(91, 91, 91, 255));
	g_Drawing.FilledRect(x, y, 1, barheight - 1, Color(91, 91, 91, 255));

	itemscount++;
}

void GUI::CheckBox(int column, bool& var, const char* name)
{
	itemheight[column] += 16;

	if (column == 0)
	{
		g_Drawing.FilledRect(columns[column] + 16, itemheight[column] + 3, 9, 9, g_CVars.Colors.tabs_fill);

		if (g_Stuff.Mouse.IsInBox(columns[column] + 13, itemheight[column], 15, 15)) g_Drawing.GradientHorizontal(columns[column] + 16, itemheight[column] + 3, 9, 9, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 128);
		else g_Drawing.OutlinedRect(columns[column] + 16, itemheight[column] + 3, 9, 9, Color::Black());

		if (g_Stuff.Mouse.Click(columns[column] + 13, itemheight[column], 15, 15)) var = !var;
		if (var) g_Drawing.GradientHorizontal(columns[column] + 17, itemheight[column] + 4, 7, 7, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 255);
		g_Drawing.MenuStringNormal(false, true, columns[column] + 33, itemheight[column] + 7, Color(200, 200, 200), name);
	}
	else if (column == 1)
	{
		g_Drawing.FilledRect(columns[column] + 12, itemheight[column] + 3, 9, 9, g_CVars.Colors.tabs_fill);

		if (g_Stuff.Mouse.IsInBox(columns[column] + 9, itemheight[column], 15, 15)) g_Drawing.GradientHorizontal(columns[column] + 12, itemheight[column] + 3, 9, 9, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 128);
		else g_Drawing.OutlinedRect(columns[column] + 12, itemheight[column] + 3, 9, 9, Color::Black());

		if (g_Stuff.Mouse.Click(columns[column] + 9, itemheight[column], 15, 15)) var = !var;
		if (var) g_Drawing.GradientHorizontal(columns[column] + 13, itemheight[column] + 4, 7, 7, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 255);
		g_Drawing.MenuStringNormal(false, true, columns[column] + 29, itemheight[column] + 7, Color(200, 200, 200), name);
	}

	itemscount++;
}

void GUI::PseudoCombo(int column, int& var, int min, int max, const char* name, const char* value)
{
	if (column == 0)
	{
		itemheight[column] += 16;
		g_Drawing.MenuStringNormal(false, true, columns[column] + (tabs[3].w / 2) + tabs[2].w - 43, itemheight[0] + 7, Color(200, 200, 200), name);

		if (g_Stuff.Mouse.Click(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w - 15, 15))
		{
			var++;
			if (var > max) var = min;
		}

		if (g_Stuff.Mouse.RightClick(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w - 15, 15))
		{
			var--;
			if (var < min) var = max;
		}

		int col = 80;
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w - 15, 1, Color(col, col, col, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column] + 1, tabs[2].w - 15, 1, Color(col - 2, col - 2, col - 2, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column] + 2, tabs[2].w - 15, 1, Color(col - 4, col - 4, col - 4, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column] + 3, tabs[2].w - 15, 1, Color(col - 8, col - 8, col - 8, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column] + 4, tabs[2].w - 15, 1, Color(col - 12, col - 12, col - 12, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column] + 5, tabs[2].w - 15, 1, Color(col - 14, col - 14, col - 14, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column] + 6, tabs[2].w - 15, 9, Color(col - 16, col - 16, col - 16, 255));

		if (g_Stuff.Mouse.IsInBox(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w - 15, 15)) g_Drawing.GradientHorizontal(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w - 15, 15, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 128);
		if (g_Stuff.Mouse.Click(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w - 15, 15)) g_Drawing.GradientHorizontal(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w - 15, 15, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 255);

		g_Drawing.MenuStringNormal(true, true, columns[column] + (tabs[3].w / 2) - 36 + ((tabs[2].w - 15) / 2), itemheight[column] + 7, Color(200, 200, 200), value);
		g_Drawing.OutlinedRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w - 15, 15, Color(51, 51, 51, 255));

		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w - 16, 1, Color(91, 91, 91, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], 1, 14, Color(91, 91, 91, 255));
	}
	else if (column == 1)
	{
		itemheight[column] += 16;
		g_Drawing.MenuStringNormal(false, true, columns[column] + (tabs[3].w / 2) + tabs[2].w - 47, itemheight[column] + 7, Color(200, 200, 200), name);

		if (g_Stuff.Mouse.Click(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w - 15, 15))
		{
			var++;
			if (var > max) var = min;
		}

		if (g_Stuff.Mouse.RightClick(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w - 15, 15))
		{
			var--;
			if (var < min) var = max;
		}

		int col = 80;
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w - 15, 1, Color(col, col, col, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column] + 1, tabs[4].w - 15, 1, Color(col - 2, col - 2, col - 2, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column] + 2, tabs[4].w - 15, 1, Color(col - 4, col - 4, col - 4, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column] + 3, tabs[4].w - 15, 1, Color(col - 8, col - 8, col - 8, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column] + 4, tabs[4].w - 15, 1, Color(col - 12, col - 12, col - 12, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column] + 5, tabs[4].w - 15, 1, Color(col - 14, col - 14, col - 14, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column] + 6, tabs[4].w - 15, 9, Color(col - 16, col - 16, col - 16, 255));

		if (g_Stuff.Mouse.IsInBox(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w - 15, 15)) g_Drawing.GradientHorizontal(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w - 15, 15, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 128);
		if (g_Stuff.Mouse.Click(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w - 15, 15)) g_Drawing.GradientHorizontal(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w - 15, 15, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 255);

		g_Drawing.MenuStringNormal(true, true, columns[column] + (tabs[3].w / 2) - 40 + ((tabs[4].w - 15) / 2), itemheight[column] + 7, Color(200, 200, 200), value);
		g_Drawing.OutlinedRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w - 15, 15, Color(51, 51, 51, 255));

		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w - 16, 1, Color(91, 91, 91, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], 1, 14, Color(91, 91, 91, 255));
	}

	itemscount++;
}

void GUI::ClickBox(int column, bool& var, const char* name)
{
	if (column == 0)
	{
		itemheight[column] += 16;
		int halfwidth = (tabs[2].w + 75) / 2;

		if (g_Stuff.Mouse.Click(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w + 75, 15))
		{
			var = !var;
		}

		if (g_Stuff.Mouse.RightClick(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w + 75, 15))
		{
			var = !var;
		}

		int col = 80;
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w + 75, 1, Color(col, col, col, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column] + 1, tabs[2].w + 75, 1, Color(col - 2, col - 2, col - 2, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column] + 2, tabs[2].w + 75, 1, Color(col - 4, col - 4, col - 4, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column] + 3, tabs[2].w + 75, 1, Color(col - 8, col - 8, col - 8, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column] + 4, tabs[2].w + 75, 1, Color(col - 12, col - 12, col - 12, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column] + 5, tabs[2].w + 75, 1, Color(col - 14, col - 14, col - 14, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column] + 6, tabs[2].w + 75, 9, Color(col - 16, col - 16, col - 16, 255));

		if (g_Stuff.Mouse.IsInBox(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w + 75, 15)) g_Drawing.GradientHorizontal(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w + 75, 15, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 128);
		if (g_Stuff.Mouse.Click(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w + 75, 15)) g_Drawing.GradientHorizontal(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w + 75, 15, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 255);

		g_Drawing.OutlinedRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w + 75, 15, Color(51, 51, 51, 255));

		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], tabs[2].w + 74, 1, Color(91, 91, 91, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 36, itemheight[column], 1, 14, Color(91, 91, 91, 255));

		g_Drawing.MenuStringNormal(true, true, columns[column] + (tabs[3].w / 2) + halfwidth - 36, itemheight[0] + 7, Color(200, 200, 200), name);
	}
	else if (column == 1)
	{
		itemheight[column] += 16;
		int halfwidth = (tabs[2].w + 75) / 2;

		if (g_Stuff.Mouse.Click(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w + 75, 15))
		{
			var = !var;
		}

		if (g_Stuff.Mouse.RightClick(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w + 75, 15))
		{
			var = !var;
		}

		int col = 80;
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w + 75, 1, Color(col, col, col, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column] + 1, tabs[4].w + 75, 1, Color(col - 2, col - 2, col - 2, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column] + 2, tabs[4].w + 75, 1, Color(col - 4, col - 4, col - 4, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column] + 3, tabs[4].w + 75, 1, Color(col - 8, col - 8, col - 8, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column] + 4, tabs[4].w + 75, 1, Color(col - 12, col - 12, col - 12, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column] + 5, tabs[4].w + 75, 1, Color(col - 14, col - 14, col - 14, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column] + 6, tabs[4].w + 75, 9, Color(col - 16, col - 16, col - 16, 255));

		if (g_Stuff.Mouse.IsInBox(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w + 75, 15)) g_Drawing.GradientHorizontal(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w + 75, 15, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 128);
		if (g_Stuff.Mouse.Click(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w + 75, 15)) g_Drawing.GradientHorizontal(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w + 75, 15, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 255);

		g_Drawing.OutlinedRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w + 75, 15, Color(51, 51, 51, 255));

		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], tabs[4].w + 74, 1, Color(91, 91, 91, 255));
		g_Drawing.FilledRect(columns[column] + (tabs[3].w / 2) - 40, itemheight[column], 1, 14, Color(91, 91, 91, 255));

		g_Drawing.MenuStringNormal(true, true, columns[column] + (tabs[3].w / 2) + halfwidth - 40, itemheight[column] + 7, Color(200, 200, 200), name);
	}

	itemscount++;
}

void GUI::Section(bool first, int column, int items, const char* name)
{
	itemscount = 0;
	if (!first) itemheight[column] += 32;

	int x, y, w, h;

	g_Drawing.MenuStringNormal(true, true, columns[column] + tabs[1].w, itemheight[column] + 7, Color(230, 230, 230), name);
	Color clr_ = Color(g_CVars.Colors.gui_sections.r(), g_CVars.Colors.gui_sections.g(), g_CVars.Colors.gui_sections.b(), 160);

	if (column == 0)
	{
		x = columns[column] + 8;
		y = itemheight[column] + 7;
		w = tabs[1].w + tabs[2].w - 12;
		h = 16 * (items + 1);

		int wfix1 = w * .5f;
		int wfix2 = w - wfix1;
		int size1 = g_flMenuFontNormalSize * .5f;
		int size2 = g_flMenuFontNormalSize - size1;
		wfix1 -= size1 + 7;
		wfix2 -= size2;

		int xfix = x + (w * .5f) + size2;

		// top
		g_Drawing.FilledRect(x, y, wfix1, 1, Color(0, 0, 0, 160));
		g_Drawing.FilledRect(x + 2, y + 1, wfix1 - 2, 1, clr_);

		g_Drawing.FilledRect(xfix, y, wfix2, 1, Color(0, 0, 0, 160));
		g_Drawing.FilledRect(xfix, y + 1, wfix2 - 1, 1, clr_);

		// left
		g_Drawing.FilledRect(x, y, 1, h, Color(0, 0, 0, 160));
		g_Drawing.FilledRect(x + 1, y + 1, 1, h - 2, clr_);

		// right
		g_Drawing.FilledRect(x + w, y, 1, h, Color(0, 0, 0, 160));
		g_Drawing.FilledRect(x + w - 1, y + 1, 1, h - 2, clr_);

		// down
		g_Drawing.FilledRect(x, y + h, w + 1, 1, Color(0, 0, 0, 160));
		g_Drawing.FilledRect(x + 1, y + h - 1, w - 1, 1, clr_);
	}
	else if (column == 1)
	{
		x = columns[column] + 4;
		y = itemheight[column] + 7;
		w = tabs[1].w + tabs[2].w - 12;
		h = 16 * (items + 1);

		int wfix1 = w * .5f;
		int wfix2 = w - wfix1;
		int size1 = g_flMenuFontNormalSize * .5f;
		int size2 = g_flMenuFontNormalSize - size1;
		wfix1 -= size1 + 3;
		wfix2 -= size2;

		int xfix = x + (w * .5f) + size2 + 3;

		// top
		g_Drawing.FilledRect(x, y, wfix1, 1, Color(0, 0, 0, 160));
		g_Drawing.FilledRect(x + 2, y + 1, wfix1 - 2, 1, clr_);

		g_Drawing.FilledRect(xfix, y, wfix2 - 2, 1, Color(0, 0, 0, 160));
		g_Drawing.FilledRect(xfix, y + 1, wfix2 - 3, 1, clr_);

		// left
		g_Drawing.FilledRect(x, y, 1, h, Color(0, 0, 0, 160));
		g_Drawing.FilledRect(x + 1, y + 1, 1, h - 2, clr_);

		// right
		g_Drawing.FilledRect(x + w, y, 1, h, Color(0, 0, 0, 160));
		g_Drawing.FilledRect(x + w - 1, y + 1, 1, h - 2, clr_);

		// down
		g_Drawing.FilledRect(x, y + h, w + 1, 1, Color(0, 0, 0, 160));
		g_Drawing.FilledRect(x + 1, y + h - 1, w - 1, 1, clr_);
	}
}

#define LEFT 0
#define RIGHT 1

struct list_s
{
	int index;
}list_s[64];

static bool update = true;

void LoadColors()
{
	g_CVars.ColorSelector.CurrentColor[0][0][0][0] = g_CVars.ColorSelector.ESP.CT.r();
	g_CVars.ColorSelector.CurrentColor[0][0][0][1] = g_CVars.ColorSelector.ESP.CT.g();
	g_CVars.ColorSelector.CurrentColor[0][0][0][2] = g_CVars.ColorSelector.ESP.CT.b();
	g_CVars.ColorSelector.CurrentColor[0][0][0][3] = g_CVars.ColorSelector.ESP.CT.a();

	g_CVars.ColorSelector.CurrentColor[0][1][0][0] = g_CVars.ColorSelector.ESP.TT.r();
	g_CVars.ColorSelector.CurrentColor[0][1][0][1] = g_CVars.ColorSelector.ESP.TT.g();
	g_CVars.ColorSelector.CurrentColor[0][1][0][2] = g_CVars.ColorSelector.ESP.TT.b();
	g_CVars.ColorSelector.CurrentColor[0][1][0][3] = g_CVars.ColorSelector.ESP.TT.a();

	g_CVars.ColorSelector.CurrentColor[0][2][0][0] = g_CVars.ColorSelector.ESP.Wpn.r();
	g_CVars.ColorSelector.CurrentColor[0][2][0][1] = g_CVars.ColorSelector.ESP.Wpn.g();
	g_CVars.ColorSelector.CurrentColor[0][2][0][2] = g_CVars.ColorSelector.ESP.Wpn.b();
	g_CVars.ColorSelector.CurrentColor[0][2][0][3] = g_CVars.ColorSelector.ESP.Wpn.a();

	g_CVars.ColorSelector.CurrentColor[1][0][0][0] = g_CVars.ColorSelector.Chams.CTVis.r();
	g_CVars.ColorSelector.CurrentColor[1][0][0][1] = g_CVars.ColorSelector.Chams.CTVis.g();
	g_CVars.ColorSelector.CurrentColor[1][0][0][2] = g_CVars.ColorSelector.Chams.CTVis.b();
	g_CVars.ColorSelector.CurrentColor[1][0][0][3] = g_CVars.ColorSelector.Chams.CTVis.a();

	g_CVars.ColorSelector.CurrentColor[1][0][1][0] = g_CVars.ColorSelector.Chams.CTInvis.r();
	g_CVars.ColorSelector.CurrentColor[1][0][1][1] = g_CVars.ColorSelector.Chams.CTInvis.g();
	g_CVars.ColorSelector.CurrentColor[1][0][1][2] = g_CVars.ColorSelector.Chams.CTInvis.b();
	g_CVars.ColorSelector.CurrentColor[1][0][1][3] = g_CVars.ColorSelector.Chams.CTInvis.a();

	g_CVars.ColorSelector.CurrentColor[1][0][2][0] = g_CVars.ColorSelector.Chams.CTOutline.r();
	g_CVars.ColorSelector.CurrentColor[1][0][2][1] = g_CVars.ColorSelector.Chams.CTOutline.g();
	g_CVars.ColorSelector.CurrentColor[1][0][2][2] = g_CVars.ColorSelector.Chams.CTOutline.b();
	g_CVars.ColorSelector.CurrentColor[1][0][2][3] = g_CVars.ColorSelector.Chams.CTOutline.a();

	g_CVars.ColorSelector.CurrentColor[1][1][0][0] = g_CVars.ColorSelector.Chams.TTVis.r();
	g_CVars.ColorSelector.CurrentColor[1][1][0][1] = g_CVars.ColorSelector.Chams.TTVis.g();
	g_CVars.ColorSelector.CurrentColor[1][1][0][2] = g_CVars.ColorSelector.Chams.TTVis.b();
	g_CVars.ColorSelector.CurrentColor[1][1][0][3] = g_CVars.ColorSelector.Chams.TTVis.a();

	g_CVars.ColorSelector.CurrentColor[1][1][1][0] = g_CVars.ColorSelector.Chams.TTInvis.r();
	g_CVars.ColorSelector.CurrentColor[1][1][1][1] = g_CVars.ColorSelector.Chams.TTInvis.g();
	g_CVars.ColorSelector.CurrentColor[1][1][1][2] = g_CVars.ColorSelector.Chams.TTInvis.b();
	g_CVars.ColorSelector.CurrentColor[1][1][1][3] = g_CVars.ColorSelector.Chams.TTInvis.a();

	g_CVars.ColorSelector.CurrentColor[1][1][2][0] = g_CVars.ColorSelector.Chams.TTOutline.r();
	g_CVars.ColorSelector.CurrentColor[1][1][2][1] = g_CVars.ColorSelector.Chams.TTOutline.g();
	g_CVars.ColorSelector.CurrentColor[1][1][2][2] = g_CVars.ColorSelector.Chams.TTOutline.b();
	g_CVars.ColorSelector.CurrentColor[1][1][2][3] = g_CVars.ColorSelector.Chams.TTOutline.a();

	g_CVars.ColorSelector.CurrentColor[1][2][0][0] = g_CVars.ColorSelector.Chams.WpnVis.r();
	g_CVars.ColorSelector.CurrentColor[1][2][0][1] = g_CVars.ColorSelector.Chams.WpnVis.g();
	g_CVars.ColorSelector.CurrentColor[1][2][0][2] = g_CVars.ColorSelector.Chams.WpnVis.b();
	g_CVars.ColorSelector.CurrentColor[1][2][0][3] = g_CVars.ColorSelector.Chams.WpnVis.a();

	g_CVars.ColorSelector.CurrentColor[1][2][1][0] = g_CVars.ColorSelector.Chams.WpnInvis.r();
	g_CVars.ColorSelector.CurrentColor[1][2][1][1] = g_CVars.ColorSelector.Chams.WpnInvis.g();
	g_CVars.ColorSelector.CurrentColor[1][2][1][2] = g_CVars.ColorSelector.Chams.WpnInvis.b();
	g_CVars.ColorSelector.CurrentColor[1][2][1][3] = g_CVars.ColorSelector.Chams.WpnInvis.a();

	g_CVars.ColorSelector.CurrentColor[1][2][2][0] = g_CVars.ColorSelector.Chams.WpnOutline.r();
	g_CVars.ColorSelector.CurrentColor[1][2][2][1] = g_CVars.ColorSelector.Chams.WpnOutline.g();
	g_CVars.ColorSelector.CurrentColor[1][2][2][2] = g_CVars.ColorSelector.Chams.WpnOutline.b();
	g_CVars.ColorSelector.CurrentColor[1][2][2][3] = g_CVars.ColorSelector.Chams.WpnOutline.a();

}

void SetColors()
{
	g_CVars.ColorSelector.ESP.CT = Color(g_CVars.ColorSelector.CurrentColor[0][0][0][0], g_CVars.ColorSelector.CurrentColor[0][0][0][1], g_CVars.ColorSelector.CurrentColor[0][0][0][2], g_CVars.ColorSelector.CurrentColor[0][0][0][3]);
	g_CVars.ColorSelector.ESP.TT = Color(g_CVars.ColorSelector.CurrentColor[0][1][0][0], g_CVars.ColorSelector.CurrentColor[0][1][0][1], g_CVars.ColorSelector.CurrentColor[0][1][0][2], g_CVars.ColorSelector.CurrentColor[0][1][0][3]);
	g_CVars.ColorSelector.ESP.Wpn = Color(g_CVars.ColorSelector.CurrentColor[0][2][0][0], g_CVars.ColorSelector.CurrentColor[0][2][0][1], g_CVars.ColorSelector.CurrentColor[0][2][0][2], g_CVars.ColorSelector.CurrentColor[0][2][0][3]);

	g_CVars.ColorSelector.Chams.CTVis = Color(g_CVars.ColorSelector.CurrentColor[1][0][0][0], g_CVars.ColorSelector.CurrentColor[1][0][0][1], g_CVars.ColorSelector.CurrentColor[1][0][0][2], g_CVars.ColorSelector.CurrentColor[1][0][0][3]);
	g_CVars.ColorSelector.Chams.CTInvis = Color(g_CVars.ColorSelector.CurrentColor[1][0][1][0], g_CVars.ColorSelector.CurrentColor[1][0][1][1], g_CVars.ColorSelector.CurrentColor[1][0][1][2], g_CVars.ColorSelector.CurrentColor[1][0][1][3]);
	g_CVars.ColorSelector.Chams.CTOutline = Color(g_CVars.ColorSelector.CurrentColor[1][0][2][0], g_CVars.ColorSelector.CurrentColor[1][0][2][1], g_CVars.ColorSelector.CurrentColor[1][0][2][2], g_CVars.ColorSelector.CurrentColor[1][0][2][3]);

	g_CVars.ColorSelector.Chams.TTVis = Color(g_CVars.ColorSelector.CurrentColor[1][1][0][0], g_CVars.ColorSelector.CurrentColor[1][1][0][1], g_CVars.ColorSelector.CurrentColor[1][1][0][2], g_CVars.ColorSelector.CurrentColor[1][1][0][3]);
	g_CVars.ColorSelector.Chams.TTInvis = Color(g_CVars.ColorSelector.CurrentColor[1][1][1][0], g_CVars.ColorSelector.CurrentColor[1][1][1][1], g_CVars.ColorSelector.CurrentColor[1][1][1][2], g_CVars.ColorSelector.CurrentColor[1][1][1][3]);
	g_CVars.ColorSelector.Chams.TTOutline = Color(g_CVars.ColorSelector.CurrentColor[1][1][2][0], g_CVars.ColorSelector.CurrentColor[1][1][2][1], g_CVars.ColorSelector.CurrentColor[1][1][2][2], g_CVars.ColorSelector.CurrentColor[1][1][2][3]);

	g_CVars.ColorSelector.Chams.WpnVis = Color(g_CVars.ColorSelector.CurrentColor[1][2][0][0], g_CVars.ColorSelector.CurrentColor[1][2][0][1], g_CVars.ColorSelector.CurrentColor[1][2][0][2], g_CVars.ColorSelector.CurrentColor[1][2][0][3]);
	g_CVars.ColorSelector.Chams.WpnInvis = Color(g_CVars.ColorSelector.CurrentColor[1][2][1][0], g_CVars.ColorSelector.CurrentColor[1][2][1][1], g_CVars.ColorSelector.CurrentColor[1][2][1][2], g_CVars.ColorSelector.CurrentColor[1][2][1][3]);
	g_CVars.ColorSelector.Chams.WpnOutline = Color(g_CVars.ColorSelector.CurrentColor[1][2][2][0], g_CVars.ColorSelector.CurrentColor[1][2][2][1], g_CVars.ColorSelector.CurrentColor[1][2][2][2], g_CVars.ColorSelector.CurrentColor[1][2][2][3]);
}

void GUI::Menu(int x, int y, int w, int h)
{
	static bool Init = false;
	if (Init == false)
	{
		Init = true;
		activetab = 1;
	}

	static int titlebar = 20;
	static int tabheight = 25;

	int dragfix_x = x - 10;
	int dragfix_y = y - 10;
	int dragfix_w = w + 20;
	int dragfix_h = titlebar + 10;

	g_Stuff.Mouse.DragMenu(dragfix_x, dragfix_y, dragfix_w, dragfix_h);
	g_Drawing.FilledRect(x, y, w, h, g_CVars.Colors.gui_fill); // gui fill

	g_Drawing.OutlinedRect(x, y, w, h, g_CVars.Colors.gui_outline2); // gui outline
	g_Drawing.OutlinedRect(x + 1, y + 1, w - 2, h - 2, g_CVars.Colors.inside_outline); // gui outline
	g_Drawing.OutlinedRect( x + 1, y + 1, w - 2, 1, g_CVars.Colors.maincolor );
	g_Drawing.OutlinedRect( x + 1, y + 2, w - 2, 1, g_CVars.Colors.maincolorfade );

	/*********************************************************************************************************/

	menu.x = x + 5;
	menu.y = y + titlebar + (((h - titlebar) - (h - titlebar)));
	menu.w = w - 10;
	menu.h = h - titlebar - 5;

	/*********************************************************************************************************/

	g_Drawing.FilledRect(menu.x, menu.y, menu.w, menu.h, g_CVars.Colors.inside_fill); // menu fill
	g_Drawing.FilledRect( menu.x, menu.y, menu.w, tabheight, g_CVars.Colors.tabs_fill ); // tabs fill

	 /*********************************************************************************************************/

	g_Drawing.MenuStringNormal(false, true, x + 6, y + 9, Color(g_CVars.Visuals.ESP.GuiRed, g_CVars.Visuals.ESP.GuiGreen, g_CVars.Visuals.ESP.GuiBlue, g_CVars.Visuals.ESP.GuiAlpha), "5.0");

	menu.x = x + 5;
	menu.y = y + titlebar + (((h - titlebar) - (h - titlebar)));
	menu.w = w - 10;
	menu.h = h - titlebar - 5;

	/*********************************************************************************************************/

	g_Drawing.FilledRect(menu.x, menu.y, menu.w, menu.h, g_CVars.Colors.inside_fill); // menu fill

	/*********************************************************************************************************/

	tabs[1].x = menu.x;
	tabs[1].y = menu.y;
	tabs[1].w = (menu.w * .25f);
	tabs[1].h = tabheight;
	tabs[1].half = tabs[1].h / 2;
	tabs[1].secondhalf = tabs[1].h - tabs[1].half;

	tabs[2].x = menu.x + (menu.w * .25f) - 1;
	tabs[2].y = menu.y;
	tabs[2].w = (menu.w * .25f) + 2;
	tabs[2].h = tabheight;
	tabs[2].half = tabs[2].h / 2;
	tabs[2].secondhalf = tabs[2].h - tabs[2].half;

	tabs[3].x = menu.x + (menu.w * .5f) - 1;
	tabs[3].y = menu.y;
	tabs[3].w = (menu.w * .25f) + 2;
	tabs[3].h = tabheight;
	tabs[3].half = tabs[3].h / 2;
	tabs[3].secondhalf = tabs[3].h - tabs[3].half;

	tabs[4].x = menu.x + (menu.w * .75f);
	tabs[4].y = menu.y;
	tabs[4].w = (menu.w * .25f) + 1;
	tabs[4].h = tabheight;
	tabs[4].half = tabs[4].h / 2;
	tabs[4].secondhalf = tabs[4].h - tabs[4].half;

	/*********************************************************************************************************/

	Color maincolor_ = Color(g_CVars.Colors.maincolor.r(), g_CVars.Colors.maincolor.g(), g_CVars.Colors.maincolor.b(), 160);
	Color maincolorfade_ = Color(g_CVars.Colors.maincolorfade.r(), g_CVars.Colors.maincolorfade.g(), g_CVars.Colors.maincolorfade.b(), 160);

	for (int i = 1; i <= 4; i++)
	{
		if (i == activetab) continue;

		if (g_Stuff.Mouse.IsInBox(tabs[i].x, tabs[i].y, tabs[i].w, tabs[i].h))
		{
			g_Drawing.FilledRect(tabs[i].x + 5, tabs[i].y + tabs[i].h - 1, tabs[i].w - 10, 1, maincolor_);
			g_Drawing.FilledRect(tabs[i].x + 5, tabs[i].y + tabs[i].h, tabs[i].w - 10, 1, maincolorfade_);
		}
		else
		{
			g_Drawing.FilledRect(tabs[i].x + 5, tabs[i].y + tabs[i].h - 1, tabs[i].w - 10, 1, Color(60, 60, 60, 160));
			g_Drawing.FilledRect(tabs[i].x + 5, tabs[i].y + tabs[i].h, tabs[i].w - 10, 1, Color(60, 60, 60, 160));
		}
	}

	g_Drawing.FilledRect(tabs[activetab].x + 5, tabs[activetab].y + tabs[activetab].h - 1, tabs[activetab].w - 10, 1, g_CVars.Colors.maincolor);
	g_Drawing.FilledRect(tabs[activetab].x + 5, tabs[activetab].y + tabs[activetab].h, tabs[activetab].w - 10, 1, g_CVars.Colors.maincolorfade);

	// menu outline
	g_Drawing.OutlinedRect(menu.x, menu.y - 3, menu.w, menu.h + 3, g_CVars.Colors.inside_outline);

	if (g_Stuff.Mouse.Click(tabs[1].x, tabs[1].y, tabs[1].w, tabs[1].h)) activetab = 1;
	else if (g_Stuff.Mouse.Click(tabs[2].x, tabs[2].y, tabs[2].w, tabs[2].h)) activetab = 2;
	else if (g_Stuff.Mouse.Click(tabs[3].x, tabs[3].y, tabs[3].w, tabs[3].h)) activetab = 3;
	else if (g_Stuff.Mouse.Click(tabs[4].x, tabs[4].y, tabs[4].w, tabs[4].h)) activetab = 4;

	g_Drawing.MenuStringBold(true, true, tabs[1].x + tabs[1].w * .5f, tabs[1].y + tabs[1].h * .5f, Color(230, 230, 230), "aimbot");
	g_Drawing.MenuStringBold(true, true, tabs[2].x + tabs[2].w * .5f, tabs[2].y + tabs[2].h * .5f, Color(230, 230, 230), "visuals");
	g_Drawing.MenuStringBold(true, true, tabs[3].x + tabs[3].w * .5f, tabs[3].y + tabs[3].h * .5f, Color(230, 230, 230), "miscellaneous");
	g_Drawing.MenuStringBold(true, true, tabs[4].x + tabs[4].w * .5f, tabs[4].y + tabs[4].h * .5f, Color(230, 230, 230), "player list");

	/*********************************************************************************************************/

	columns[0] = tabs[1].x;
	columns[1] = tabs[3].x - 1;

	if (activetab == 1)
	{
		itemheight[0] = menu.y + tabs[1].h + 5;
		itemheight[1] = menu.y + tabs[1].h + 5;

		Section(true, LEFT, 9, "aimbot");
		CheckBox(LEFT, g_CVars.Aimbot.Active, "active");
		CheckBox(LEFT, g_CVars.Aimbot.AutoShoot, "auto fire");
		CheckBox(LEFT, g_CVars.Aimbot.AutoPistol, "auto pistol");
		CheckBox(LEFT, g_CVars.Aimbot.Silent, "no view change");
		CheckBox(LEFT, g_CVars.Aimbot.PerfectSilent, "perfect silent");
		CheckBox(LEFT, g_CVars.Aimbot.BodyAWP, "body awp");
		CheckBox(LEFT, g_CVars.Aimbot.AutoWall, "auto wall");
		CheckBox(LEFT, g_CVars.Aimbot.AntiSMAC, "anti smac");
		CheckBox(LEFT, g_CVars.Aimbot.FriendlyFire, "friendly fire");

		// ========================================================================================================

		Section(false, LEFT, 7, "triggerbot");
		CheckBox(LEFT, g_CVars.Triggerbot.Active, "active");
		CheckBox(LEFT, g_CVars.Triggerbot.Seed, "seed");
		CheckBox(LEFT, g_CVars.Triggerbot.Spread, "spread");
		CheckBox(LEFT, g_CVars.Triggerbot.Recoil, "recoil");

		std::array< std::string, 4 > triggerstrength =
		{
			"low", "medium", "high", "extra"
		};

		PseudoCombo(LEFT, g_CVars.Triggerbot.Strength, 0, 3, "strength", triggerstrength.at(g_CVars.Triggerbot.Strength).c_str());

		std::array< std::string, 4 > triggerhitbox = { "head", "upper body", "lower body", "full body" };
		PseudoCombo(LEFT, g_CVars.Triggerbot.Hitbox, 0, 3, "hitbox", triggerhitbox.at(g_CVars.Triggerbot.Hitbox).c_str());

		std::array< std::string, 6 > triggerkey = { "auto", "mouse 1", "mouse 2", "mouse 3", "mouse 4", "mouse 5" };
		PseudoCombo(LEFT, g_CVars.Triggerbot.Key, 0, 5, "key", triggerkey.at(g_CVars.Triggerbot.Key).c_str());

		// ========================================================================================================

		Section(true, RIGHT, 9, "adjustments");

		std::array< std::string, 6 > aimkey = { "auto", "mouse 1", "mouse 2", "mouse 3", "mouse 4", "mouse 5" };
		PseudoCombo(RIGHT, g_CVars.Aimbot.Key, 0, 5, "key", aimkey.at(g_CVars.Aimbot.Key).c_str());

		std::array< std::string, 4 > aimbothitbox = { "head", "neck", "chest", "stomach" };
		static int hitboxselect = 0;
		PseudoCombo(RIGHT, hitboxselect, 0, 3, "hitbox", aimbothitbox.at(hitboxselect).c_str());

		if (hitboxselect == 0) g_CVars.Aimbot.Hitbox = 12;
		else if (hitboxselect == 1) g_CVars.Aimbot.Hitbox = 11;
		else if (hitboxselect == 2) g_CVars.Aimbot.Hitbox = 10;
		else if (hitboxselect == 3) g_CVars.Aimbot.Hitbox = 9;

		std::array< std::string, 4 > hitscan = { "off", "low", "medium", "high" };
		PseudoCombo(RIGHT, g_CVars.Aimbot.HitScan, 0, 3, "hitbox scan", hitscan.at(g_CVars.Aimbot.HitScan).c_str());

		std::array< std::string, 3 > multispot = { "off", "main spot", "all hitboxes" };
		PseudoCombo(RIGHT, g_CVars.Aimbot.MultiSpot, 0, 2, "multi spot", multispot.at(g_CVars.Aimbot.MultiSpot).c_str());

		Slider(RIGHT, true, tabs[4].w - 25, 0, 100, g_CVars.Aimbot.PointScale, "point scale", "%%");

		std::array< std::string, 5 > heightmode = { "auto", "origin", "center", "center fixed", "highest" };
		PseudoCombo(RIGHT, g_CVars.Aimbot.HitboxMode, 0, 4, "height mode", heightmode.at(g_CVars.Aimbot.HitboxMode).c_str());

		std::array< std::string, 4 > targetselection = { "distance", "health", "next shoot", "random" };
		PseudoCombo(RIGHT, g_CVars.Aimbot.TargetSelection, 0, 3, "targeting", targetselection.at(g_CVars.Aimbot.TargetSelection).c_str());

		Slider(RIGHT, true, tabs[4].w - 25, 0, 100, g_CVars.Aimbot.MinDamage, "min damage");

		std::array< std::string, 3 > positionadjustment = { "off", "on", "extrapolate" };
		PseudoCombo(RIGHT, g_CVars.Aimbot.Interpolation.LagPrediction, 0, 2, "pos adjustment", positionadjustment.at(g_CVars.Aimbot.Interpolation.LagPrediction).c_str());

		// ========================================================================================================

		Section(false, RIGHT, 4, "accuracy");
		CheckBox(RIGHT, g_CVars.Accuracy.PerfectAccuracy, "anti recoil/spread");
		CheckBox(RIGHT, g_CVars.Accuracy.ForceSeed, "force seed");

		std::array< std::string, 4 > spreadmode = { /*NULL*/XorStr<0x65,5,0xA4FCA922>("\x2B\x33\x2B\x24" + 0xA4FCA922).s, "classic", "iterative", "rotation" };
		PseudoCombo(RIGHT, g_CVars.Accuracy.NoSpreadMode, 1, 3, "spread mode", spreadmode.at(g_CVars.Accuracy.NoSpreadMode).c_str());

		CheckBox(RIGHT, g_CVars.Aimbot.Resolver.Active, "resolver");

		// ========================================================================================================

		Section(false, RIGHT, 3, "snap limiter");
		CheckBox(RIGHT, g_CVars.Aimbot.SnapLimiter, "active");

		Slider(RIGHT, true, tabs[4].w - 25, 0, 180, g_CVars.Aimbot.AngleLimit, "limit");
		Slider(RIGHT, true, tabs[4].w - 25, 0.0, 1.0, g_CVars.Aimbot.AngleLimitTens, "limit tens");

		// ========================================================================================================

		
		

									  // ========================================================================================================

		if (itemheight[0] > itemheight[1]) g_CVars.Menu.h = itemheight[0] - menu.y + 56;
		else if (itemheight[1] > itemheight[0]) g_CVars.Menu.h = itemheight[1] - menu.y + 56;
	}

	// ========================================================================================================

	if (activetab == 2)
	{
		itemheight[0] = menu.y + tabs[1].h + 5;
		itemheight[1] = menu.y + tabs[1].h + 5;

		Section(true, LEFT, 12, "esp");
		CheckBox(LEFT, g_CVars.Visuals.ESP.Box, "box");
		CheckBox(LEFT, g_CVars.Visuals.ESP.Name, "name");
		CheckBox(LEFT, g_CVars.Visuals.ESP.Health, "health");
		CheckBox(LEFT, g_CVars.Visuals.ESP.Armor, "armor");
		CheckBox(LEFT, g_CVars.Visuals.ESP.Weapon, "weapon");
		CheckBox(LEFT, g_CVars.Visuals.ESP.Bone, "bone");
		CheckBox(LEFT, g_CVars.Visuals.ESP.HistoryTicks, "history ticks");
		CheckBox(LEFT, g_CVars.Visuals.ESP.AimSpot, "aim spot");
		CheckBox(LEFT, g_CVars.Visuals.ESP.Hit, "hit esp");
		CheckBox(LEFT, g_CVars.Visuals.ESP.Hitmarker, "hitmarker");
		CheckBox(LEFT, g_CVars.Visuals.ESP.Ground, "ground");
		CheckBox(LEFT, g_CVars.Visuals.ESP.EnemyOnly, "enemy only");


		// ========================================================================================================

		Section(false, LEFT, 6, "chams");
		CheckBox(LEFT, g_CVars.Visuals.Chams.Active, "players");
		CheckBox(LEFT, g_CVars.Visuals.Chams.Weapons, "weapons");
		CheckBox(LEFT, g_CVars.Visuals.Chams.Shadows, "shadows");
		CheckBox(LEFT, g_CVars.Visuals.Chams.Outline, "outline");
		CheckBox(LEFT, g_CVars.Visuals.Chams.HandsOutline, "hands outline");
		CheckBox(LEFT, g_CVars.Visuals.Chams.EnemyOnly, "enemy only");

		// ========================================================================================================

		Section(true, RIGHT, 8, "others");
		CheckBox(RIGHT, g_CVars.Visuals.Radar, "radar");
		CheckBox(RIGHT, g_CVars.Visuals.NoSky, "no sky");
		CheckBox(RIGHT, g_CVars.Visuals.NoSmoke, "no smoke");
		CheckBox(RIGHT, g_CVars.Visuals.NoFlash, "no flash");
		CheckBox(RIGHT, g_CVars.Visuals.NoHands, "no hands");
		CheckBox(RIGHT, g_CVars.Visuals.NoVisualRecoil, "no visual recoil");

		Slider(1, true, tabs[4].w - 25, 0.0, 1.0, g_CVars.Visuals.ASUS, "asus");
		Slider(1, true, tabs[4].w - 25, 0.0, 1.0, g_CVars.Visuals.NightMode, "night mode");

		// ========================================================================================================

		Section(false, RIGHT, 2, "crosshair");

		std::array< std::string, 5 > crosshairtype = { "off", "cross", "dot", "swastika" , "box"};
		PseudoCombo(RIGHT, g_CVars.Visuals.Crosshair.Type, 0, 4, "type", crosshairtype.at(g_CVars.Visuals.Crosshair.Type).c_str());
		CheckBox(RIGHT, g_CVars.Visuals.Crosshair.Dynamic, "dynamic");

		// ========================================================================================================

		Section(false, RIGHT, 4, "gui");
		Slider(RIGHT, true, tabs[4].w - 25, 0, 255, g_CVars.Visuals.ESP.GuiRed, "gui red");
		Slider(RIGHT, true, tabs[4].w - 25, 0, 255, g_CVars.Visuals.ESP.GuiGreen, "gui green");
		Slider(RIGHT, true, tabs[4].w - 25, 0, 255, g_CVars.Visuals.ESP.GuiBlue, "gui blue");
		Slider(RIGHT, true, tabs[4].w - 25, 0, 255, g_CVars.Visuals.ESP.GuiAlpha, "gui alpha");

		// ========================================================================================================
		Section(false, RIGHT, 9, "color selector");

		std::array< std::string, 3 > entity = { "counter-terrorists",
			"terrorists",
			"weapons" }; 
		PseudoCombo(RIGHT, g_CVars.ColorSelector.Entity, 0, 2, "entity", entity.at(g_CVars.ColorSelector.Entity).c_str());

		std::array< std::string, 2 > element = { "esp", "chams" };
		PseudoCombo(RIGHT, g_CVars.ColorSelector.Element, 0, 1, "element", element.at(g_CVars.ColorSelector.Element).c_str());

		std::array< std::string, 3 > colorselectormode = { "visible",
			"not visible",
			"outline" };
		PseudoCombo(RIGHT, g_CVars.ColorSelector.Mode, 0, (g_CVars.ColorSelector.Element) ? 2 : 0, "mode", colorselectormode.at(g_CVars.ColorSelector.Mode).c_str());

		// CurrentColor[ 2 ][ 3 ][ 3 ][ 4 ]
		//               -    -    -    -> r, g, b, a
		//               -    -    ------> visible, not visible, outline
		//               -    -----------> cts, tts, wpns
		//               ----------------> esp, chams

		LoadColors();

		Slider(RIGHT, true, tabs[4].w - 25, 0, 255, g_CVars.ColorSelector.CurrentColor[g_CVars.ColorSelector.Element][g_CVars.ColorSelector.Entity][g_CVars.ColorSelector.Mode][0], "red");
		Slider(RIGHT, true, tabs[4].w - 25, 0, 255, g_CVars.ColorSelector.CurrentColor[g_CVars.ColorSelector.Element][g_CVars.ColorSelector.Entity][g_CVars.ColorSelector.Mode][1], "green");
		Slider(RIGHT, true, tabs[4].w - 25, 0, 255, g_CVars.ColorSelector.CurrentColor[g_CVars.ColorSelector.Element][g_CVars.ColorSelector.Entity][g_CVars.ColorSelector.Mode][2], "blue");
		Slider( RIGHT, true, tabs[ 4 ].w - 25, 0, 255, g_CVars.ColorSelector.CurrentColor[ g_CVars.ColorSelector.Element ][ g_CVars.ColorSelector.Entity ][ g_CVars.ColorSelector.Mode ][ 3 ], "Alpha" );

		SetColors();

		Color curr = Color(g_CVars.ColorSelector.CurrentColor[g_CVars.ColorSelector.Element][g_CVars.ColorSelector.Entity][g_CVars.ColorSelector.Mode][0],
			g_CVars.ColorSelector.CurrentColor[g_CVars.ColorSelector.Element][g_CVars.ColorSelector.Entity][g_CVars.ColorSelector.Mode][1],
			g_CVars.ColorSelector.CurrentColor[g_CVars.ColorSelector.Element][g_CVars.ColorSelector.Entity][g_CVars.ColorSelector.Mode][2],
			g_CVars.ColorSelector.CurrentColor[g_CVars.ColorSelector.Element][g_CVars.ColorSelector.Entity][g_CVars.ColorSelector.Mode][3]);

		g_Drawing.FilledRect(columns[RIGHT] + 12, itemheight[1] + 16, tabs[4].w + 76, 32, curr);
		itemheight[1] += 32;

		// ========================================================================================================

		if (itemheight[0] > itemheight[1]) g_CVars.Menu.h = itemheight[0] - menu.y + 56;
		else if (itemheight[1] > itemheight[0]) g_CVars.Menu.h = itemheight[1] - menu.y + 56;
	}

	// ========================================================================================================

	if (activetab == 3)
	{
		itemheight[0] = menu.y + tabs[1].h + 5;
		itemheight[1] = menu.y + tabs[1].h + 5;

		Section(true, LEFT, 17, "anti aim");
		CheckBox(LEFT, g_CVars.Miscellaneous.AntiAim.Active, "active");

		std::array< std::string, 10 > pitch = { "off", "normal", "inverse normal", "safe", "fake down", "down", "up", "lag down", "lag up", "custom " };
		PseudoCombo(LEFT, g_CVars.Miscellaneous.AntiAim.Pitch, 0, 9, "pitch", pitch.at(g_CVars.Miscellaneous.AntiAim.Pitch).c_str());
		

		std::array< std::string, 9 > yaw = { "forwards", "backwards", "sideways", "jitter", "static", "static reversed", "custom", "cool backwards", "others" };
		PseudoCombo(LEFT, g_CVars.Miscellaneous.AntiAim.Yaw, 0, 8, "yaw", yaw.at(g_CVars.Miscellaneous.AntiAim.Yaw).c_str());

		std::array< std::string, 4 > yawvariation;
		std::array< std::string, 4 > yawvariation_1 = { "normal", "fake side 1", "fake side 2", "random" };
		std::array< std::string, 4 > yawvariation_2 = { "normal", "synced", "static", "static synced" };
		std::array< std::string, 4 > yawvariation_3 = { "45 flip", "90 flip", "45 hold", "90 hold" };
		std::array< std::string, 4 > yawvariation_4 = { "additional", "static" };
		std::array< std::string, 4 > yawvariation_5 = { "spin", "m3nly", "m3nly2", "fakespin"};

		switch (g_CVars.Miscellaneous.AntiAim.Yaw)
		{
		default: yawvariation = yawvariation_1; break;
		case 3: yawvariation = yawvariation_2; break;
		case 6: yawvariation = yawvariation_4; break;
		case 7: yawvariation = yawvariation_3; break;
		case 8: yawvariation = yawvariation_5; break;
		}


		if (g_CVars.Miscellaneous.AntiAim.Yaw == 6)
		{
			if (g_CVars.Miscellaneous.AntiAim.Variation > 1) g_CVars.Miscellaneous.AntiAim.Variation = 0;
		}

		PseudoCombo(LEFT, g_CVars.Miscellaneous.AntiAim.Variation, 0, (g_CVars.Miscellaneous.AntiAim.Yaw == 6) ? 1 : 3, "yaw mode", yawvariation.at(g_CVars.Miscellaneous.AntiAim.Variation).c_str());

		Slider(LEFT, true, tabs[4].w - 25, 0, 360, g_CVars.Miscellaneous.AntiAim.CustomPitch, "pitch value");
		Slider(LEFT, true, tabs[4].w - 25, 0, 360, g_CVars.Miscellaneous.AntiAim.RealValue, "real");
		Slider(LEFT, true, tabs[4].w - 25, 0, 360, g_CVars.Miscellaneous.AntiAim.FakeValue, "fake");

		std::array< std::string, 3 > flip = { "off", "on choke", "FaceFrontTime" };
		PseudoCombo(LEFT, g_CVars.Miscellaneous.AntiAim.Flip, 0, 2, "flip", flip.at(g_CVars.Miscellaneous.AntiAim.Flip).c_str());

		//CheckBox(LEFT, g_CVars.Miscellaneous.AntiAim.Static, "inattack pitch");
		CheckBox(LEFT, g_CVars.Miscellaneous.AntiAim.WallDetection, "wall detection");

		std::array< std::string, 5 > walldtcmode = { "normal", "fake", "fake out", "custom", "jitter" };
		PseudoCombo(LEFT, g_CVars.Miscellaneous.AntiAim.WallDetectionMode, 0, 4, "wall dtc mode", walldtcmode.at(g_CVars.Miscellaneous.AntiAim.WallDetectionMode).c_str());

		Slider(LEFT, true, tabs[4].w - 25, 0, 360, g_CVars.Miscellaneous.AntiAim.EdgePitch, "edge pitch");
		Slider(LEFT, true, tabs[4].w - 25, 0, 360, g_CVars.Miscellaneous.AntiAim.RealEdge, "real edge");
		Slider(LEFT, true, tabs[4].w - 25, 0, 360, g_CVars.Miscellaneous.AntiAim.FakeEdge, "fake edge");

		

		std::array< std::string, 3 > Attargetstype = { "off", "distance", "average" };
		PseudoCombo(LEFT, g_CVars.Miscellaneous.AtTargets.Type, 0, 2, "at targets", Attargetstype.at(g_CVars.Miscellaneous.AtTargets.Type).c_str());
		Slider(LEFT, true, tabs[4].w - 25, 0, 100, g_CVars.Miscellaneous.AntiAim.SpinSpeed, "spin speed");
		CheckBox( LEFT, g_CVars.Miscellaneous.AntiAim.FakeDuck, "fake crouch" );
		CheckBox(LEFT, g_CVars.Miscellaneous.AntiAim.TurnOff, "enemy check");

		// ========================================================================================================

		Section(false, LEFT, 2, "config");

		ClickBox(LEFT, g_CVars.Miscellaneous.Load, "load");
		ClickBox(LEFT, g_CVars.Miscellaneous.Save, "save");

		// ========================================================================================================

		Section(true, RIGHT, 5, "fake lag");

		CheckBox(RIGHT, g_CVars.Miscellaneous.Fakelag.Active, "active");
		CheckBox(RIGHT, g_CVars.Miscellaneous.Fakelag.InAttack, "in attack");
		CheckBox(RIGHT, g_CVars.Miscellaneous.Fakelag.AirOnly, "air only");

		Slider(RIGHT, true, tabs[4].w - 25, 0, 14, g_CVars.Miscellaneous.Fakelag.Value, "value");

		std::array< std::string, 4 > fakelagmode = { "factor", "switch", "adaptive", "random" };
		PseudoCombo(RIGHT, g_CVars.Miscellaneous.Fakelag.Mode, 0, 3, "mode", fakelagmode.at(g_CVars.Miscellaneous.Fakelag.Mode).c_str());

		// ========================================================================================================

		Section(false, RIGHT, 2, "speedhack");

		CheckBox(RIGHT, g_CVars.Miscellaneous.Speedhack, "active (hold e)");
		Slider(RIGHT, true, tabs[4].w - 25, 0, 13, g_CVars.Miscellaneous.SpeedhackValue, "value");

		// ========================================================================================================

		Section(false, RIGHT, 11, "others");
		CheckBox(RIGHT, g_CVars.Miscellaneous.BunnyHop, "bunnyhop");
		std::array< std::string, 3 > AutoStrafeType = { "off", "rage", "assist" };
		PseudoCombo(RIGHT, g_CVars.Miscellaneous.AutoStrafe.Type, 0, 2, "auto strafe", AutoStrafeType.at(g_CVars.Miscellaneous.AutoStrafe.Type).c_str());
		CheckBox(RIGHT, g_CVars.Miscellaneous.CircleStrafe, "circle strafe (hold v)");
		CheckBox(RIGHT, g_CVars.Miscellaneous.AirStuck, "air stuck (press f)");
		CheckBox(RIGHT, g_CVars.Miscellaneous.AutoKnife, "auto knife");
		CheckBox(RIGHT, g_CVars.Miscellaneous.EdgeJump, "edge jump");
		std::array< std::string, 4 > BuyBotType = { "off", "!ak!helm", "!m249!helm", "!awp!helm" };
		PseudoCombo(RIGHT, g_CVars.Miscellaneous.BuyBot.Type, 0, 3, "buy weapon", BuyBotType.at(g_CVars.Miscellaneous.BuyBot.Type).c_str());
		CheckBox(RIGHT, g_CVars.Miscellaneous.RoundSay, "round say");
		CheckBox(RIGHT, g_CVars.Miscellaneous.LagExploit, "lag exploit (hold z)");
		CheckBox(RIGHT, g_CVars.Miscellaneous.CheatsBypass, "sv_cheats bypass");
		CheckBox(RIGHT, g_CVars.Miscellaneous.ThirdPerson, "third person (sv_cheats)");

		if (itemheight[0] > itemheight[1]) g_CVars.Menu.h = itemheight[0] - menu.y + 56;
		else if (itemheight[1] > itemheight[0]) g_CVars.Menu.h = itemheight[1] - menu.y + 56;
	}

	if (activetab == 4)
	{
		player_info_t pInfo;
		int pIndex = 0;
		for (int Index = 1; Index <= g_pGlobals->maxClients; Index++)
		{
			BasePlayer* Ent = (BasePlayer*)g_pClientEntityList->GetClientEntity(Index);
			if (!Ent || Index == g_pEngineClient->GetLocalPlayer()) continue;

			std::string strname;
			std::string strpitch;
			std::string stryaw;

			int lh = 15;
			int lw = tabs[1].w + tabs[2].w - 12;
			int lx = columns[0] + 8;
			int ly = menu.y + tabs[1].h + 16 + 5 + (pIndex * (lh + 1));

			int lw2 = tabs[4].w - 6;
			int lx2 = columns[1] + (tabs[3].w / 2) - (lw2 / 2);
			int ly2 = menu.y + tabs[1].h + 16 + 5 + (pIndex * (lh + 1));

			int lx3 = lx2 + lw2 + 4;

			g_Drawing.MenuStringNormal(true, true, lx + (lw / 2), menu.y + tabs[1].h + 5 + 7, Color(255, 255, 255, 200), "name");
			g_Drawing.MenuStringNormal(true, true, lx2 + (lw2 / 2), menu.y + tabs[1].h + 5 + 7, Color(255, 255, 255, 200), "pitch");
			g_Drawing.MenuStringNormal(true, true, lx3 + (lw2 / 2), menu.y + tabs[1].h + 5 + 7, Color(255, 255, 255, 200), "yaw");

			int col = 80;
			g_Drawing.FilledRect(lx, ly, lw, 1, Color(col, col, col, 255));
			g_Drawing.FilledRect(lx, ly + 1, lw, 1, Color(col - 2, col - 2, col - 2, 255));
			g_Drawing.FilledRect(lx, ly + 2, lw, 1, Color(col - 4, col - 4, col - 4, 255));
			g_Drawing.FilledRect(lx, ly + 3, lw, 1, Color(col - 8, col - 8, col - 8, 255));
			g_Drawing.FilledRect(lx, ly + 4, lw, 1, Color(col - 12, col - 12, col - 12, 255));
			g_Drawing.FilledRect(lx, ly + 5, lw, 1, Color(col - 14, col - 14, col - 14, 255));
			g_Drawing.FilledRect(lx, ly + 6, lw, lh - 6, Color(col - 16, col - 16, col - 16, 255));

			g_Drawing.FilledRect(lx2, ly2, lw2, 1, Color(col, col, col, 255));
			g_Drawing.FilledRect(lx2, ly2 + 1, lw2, 1, Color(col - 2, col - 2, col - 2, 255));
			g_Drawing.FilledRect(lx2, ly2 + 2, lw2, 1, Color(col - 4, col - 4, col - 4, 255));
			g_Drawing.FilledRect(lx2, ly2 + 3, lw2, 1, Color(col - 8, col - 8, col - 8, 255));
			g_Drawing.FilledRect(lx2, ly2 + 4, lw2, 1, Color(col - 12, col - 12, col - 12, 255));
			g_Drawing.FilledRect(lx2, ly2 + 5, lw2, 1, Color(col - 14, col - 14, col - 14, 255));
			g_Drawing.FilledRect(lx2, ly2 + 6, lw2, lh - 6, Color(col - 16, col - 16, col - 16, 255));

			g_Drawing.FilledRect(lx3, ly2, lw2 - 2, 1, Color(col, col, col, 255));
			g_Drawing.FilledRect(lx3, ly2 + 1, lw2 - 2, 1, Color(col - 2, col - 2, col - 2, 255));
			g_Drawing.FilledRect(lx3, ly2 + 2, lw2 - 2, 1, Color(col - 4, col - 4, col - 4, 255));
			g_Drawing.FilledRect(lx3, ly2 + 3, lw2 - 2, 1, Color(col - 8, col - 8, col - 8, 255));
			g_Drawing.FilledRect(lx3, ly2 + 4, lw2 - 2, 1, Color(col - 12, col - 12, col - 12, 255));
			g_Drawing.FilledRect(lx3, ly2 + 5, lw2 - 2, 1, Color(col - 14, col - 14, col - 14, 255));
			g_Drawing.FilledRect(lx3, ly2 + 6, lw2 - 2, lh - 6, Color(col - 16, col - 16, col - 16, 255));

			/*********************************************************************************************************/

			if (g_Stuff.Mouse.IsInBox(lx, ly, lw, lh)) g_Drawing.GradientHorizontal(lx, ly, lw, lh, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 128);

			if (g_Stuff.Mouse.Click(lx, ly, lw, lh))
			{
				g_Drawing.GradientHorizontal(lx, ly, lw, lh, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 255);
				g_CVars.PlayerList.Friend[Index] = !g_CVars.PlayerList.Friend[Index];
			}

			if (g_CVars.PlayerList.Friend[Index])
			{
				strname = "friend: %s";
				g_Drawing.GradientHorizontal(lx, ly, lw, lh, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 255);
			}
			else strname = /*%s*/XorStr<0xAE, 3, 0xD95C21C7>("\x8B\xDC" + 0xD95C21C7).s;

			/*********************************************************************************************************/

			g_pEngineClient->GetPlayerInfo(Index, &pInfo);
			g_Drawing.MenuStringNormal(true, false, lx + (lw / 2), ly + 1, Color(255, 255, 255, 200), strname.c_str(), pInfo.name);

			/*********************************************************************************************************/

			if (g_Stuff.Mouse.IsInBox(lx2, ly2, lw2, lh))g_Drawing.GradientHorizontal(lx2, ly2, lw2, lh, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 128);

			if (g_Stuff.Mouse.Click(lx2, ly2, lw2, lh))
			{
				g_Drawing.GradientHorizontal(lx2, ly2, lw2, lh, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 255);
				g_CVars.PlayerList.Pitch[Index]++;

				if (update)
				{
					// 1337 cuz i couldnt fix fullupdate call crash
					g_pEngineClient->ExecuteClientCmd("cl_fullupdate");
					update = false;
				}

				if (g_CVars.PlayerList.Pitch[Index] > 3) g_CVars.PlayerList.Pitch[Index] = 0;
			}
			else update = true;

			if (g_Stuff.Mouse.RightClick(lx2, ly2, lw2, lh))
			{
				g_Drawing.GradientHorizontal(lx2, ly2, lw2, lh, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 255);
				g_CVars.PlayerList.Pitch[Index]--;

				if (update)
				{
					g_pEngineClient->ExecuteClientCmd("cl_fullupdate");
					update = false;
				}

				if (g_CVars.PlayerList.Pitch[Index] < 0) g_CVars.PlayerList.Pitch[Index] = 3;
			}
			else update = true;

			if (g_CVars.PlayerList.Pitch[Index] == 0) strpitch = "auto";
			else if (g_CVars.PlayerList.Pitch[Index] == 1) strpitch = "down";
			else if (g_CVars.PlayerList.Pitch[Index] == 2) strpitch = "up";
			else if (g_CVars.PlayerList.Pitch[Index] == 3) strpitch = "off";

			g_Drawing.MenuStringNormal(true, false, lx2 + (lw2 / 2), ly2 + 1, Color(255, 255, 255, 200), strpitch.c_str());

			/*********************************************************************************************************/

			if (g_Stuff.Mouse.IsInBox(lx3, ly2, lw2 - 2, lh)) g_Drawing.GradientHorizontal(lx3, ly2, lw2 - 2, lh, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 128);

			if (g_Stuff.Mouse.Click(lx3, ly2, lw2 - 2, lh))
			{
				g_Drawing.GradientHorizontal(lx3, ly2, lw2 - 2, lh, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 255);
				g_CVars.PlayerList.Yaw[Index]++;

				if (update)
				{
					g_pEngineClient->ExecuteClientCmd("cl_fullupdate");
					update = false;
				}

				if (g_CVars.PlayerList.Yaw[Index] > 4) g_CVars.PlayerList.Yaw[Index] = 0;
			}
			else update = true;

			if (g_Stuff.Mouse.RightClick(lx3, ly2, lw2 - 2, lh))
			{
				g_Drawing.GradientHorizontal(lx3, ly2, lw2 - 2, lh, g_CVars.Colors.maincolor, g_CVars.Colors.maincolorfade, 255);
				g_CVars.PlayerList.Yaw[Index]--;

				if (update)
				{
					g_pEngineClient->ExecuteClientCmd("cl_fullupdate");
					update = false;
				}

				if (g_CVars.PlayerList.Yaw[Index] < 0) g_CVars.PlayerList.Yaw[Index] = 4;
			}
			else update = true;

			if (g_CVars.PlayerList.Yaw[Index] == 0) stryaw = "auto";
			else if (g_CVars.PlayerList.Yaw[Index] == 1) stryaw = "half left";
			else if (g_CVars.PlayerList.Yaw[Index] == 2) stryaw = "half right";
			else if (g_CVars.PlayerList.Yaw[Index] == 3) stryaw = "inverse";
			else if (g_CVars.PlayerList.Yaw[Index] == 4) stryaw = "off";

			g_Drawing.MenuStringNormal(true, false, lx3 + (lw2 / 2), ly2 + 1, Color(255, 255, 255, 200), stryaw.c_str());

			/*********************************************************************************************************/

			list_s[Index].index = g_CVars.PlayerList.Index;

			g_Drawing.OutlinedRect(lx, ly, lw, lh, Color(25, 25, 25, 192));
			g_Drawing.OutlinedRect(lx2, ly2, lw2, lh, Color(25, 25, 25, 192));
			g_Drawing.OutlinedRect(lx3, ly2, lw2 - 2, lh, Color(25, 25, 25, 192));

			pIndex++;
		}

		g_CVars.Menu.h = 78 + pIndex * 16;
	}
}

void GUI::Radar(int x, int y, int w, int h)
{
	int titlebar = 5;

	g_Stuff.Mouse.DragRadar(x, y, w, h);

	g_Drawing.FilledRect(x, y, w, h, g_CVars.Colors.radar_fill); // radar fill
	g_Drawing.OutlinedRect(x, y, w, h, g_CVars.Colors.radar_outline); // radar outline
	g_Drawing.OutlinedRect(x - 1, y - 1, w + 2, h + 2, g_CVars.Colors.radar_outline2); // radar outline

	//g_Drawing.MenuStringNormal(true, true, x + w / 2, y + titlebar / 10, Color::White(), "Radar");

	/*********************************************************************************************************/

	int radar_x = x + 5;
	int radar_y = y + 5;
	int radar_w = w - 10;
	int radar_h = h - 10;

	/*********************************************************************************************************/

	g_Drawing.FilledRect(radar_x, radar_y, radar_w, radar_h, g_CVars.Colors.radar_inside_fill); // inside fill

	for (int i = 0; i < 12; i++)
	{
		g_pSurface->DrawSetColor(Color(0, 0, 0, 0));
		g_pSurface->DrawLine(radar_x, radar_y + 20 * i, radar_x + radar_w, radar_y + 20 * i);
	}

	for (int i = 0; i < 12; i++)
	{
		g_pSurface->DrawSetColor(Color(0, 0, 0, 0));
		g_pSurface->DrawLine(radar_x + 20 * i, radar_y, radar_x + 20 * i, radar_y + radar_h);
	}

	g_Drawing.FilledRect(radar_x, radar_y + (radar_h / 2), radar_w, 1, g_CVars.Colors.radar_separator); // separator
	g_Drawing.FilledRect(radar_x + (radar_w / 2), radar_y, 1, radar_h, g_CVars.Colors.radar_separator); // separator #2
	g_Drawing.OutlinedRect(radar_x, radar_y, radar_w, radar_h, g_CVars.Colors.radar_inside_outline); // inside outline

	BasePlayer* LocalPlayer = (BasePlayer*)g_pClientEntityList->GetClientEntity(g_pEngineClient->GetLocalPlayer());
	if (!LocalPlayer) return;

	player_info_t PlayerInfo;
	Color colour;

	for (int Index = 1; Index <= g_pGlobals->maxClients; Index++)
	{
		BasePlayer* Ent = (BasePlayer*)g_pClientEntityList->GetClientEntity(Index);
		if (!Ent || Ent == LocalPlayer) continue;
		if (Ent->IsDormant()) continue;
		if (!(Ent->m_lifeState() == 0)) continue;

		if (g_CVars.PlayerList.Friend[Index]) colour = Color::White();
		else
		{
			if (Ent->m_iTeamNum() == 2) colour = Color::Red();
			else if (Ent->m_iTeamNum() == 3) colour = Color::LightBlue();
		}

		static int x1, yx1;
		float dx = Ent->GetAbsOrigin().x - LocalPlayer->GetAbsOrigin().x;
		float dy = Ent->GetAbsOrigin().y - LocalPlayer->GetAbsOrigin().y;
		float flAngle = g_Stuff.radarangles.y;
		float yaw = (flAngle)* (M_PI / 180.0);
		float mainViewAngles_CosYaw = cos(yaw);
		float mainViewAngles_SinYaw = sin(yaw);
		float ax = dy * (-mainViewAngles_CosYaw) + dx * mainViewAngles_SinYaw;
		float ay = dx * (-mainViewAngles_CosYaw) - dy * mainViewAngles_SinYaw;
		float range = 100 * 30;

		if (fabs(ax) > range || fabs(ay) > range)
		{
			if (ay > ax)
			{
				if (ay > -ax)
				{
					ax = range * ax / ay;
					ay = range;
				}
				else
				{
					ay = -range * ay / ax;
					ax = -range;
				}
			}
			else
			{
				if (ay > -ax)
				{
					ay = range * ay / ax;
					ax = range;
				}
				else
				{
					ax = -range * ax / ay;
					ay = -range;
				}
			}
		}

		int ScreenX = radar_x + (radar_w / 2) + int(ax / range * float(125));
		int ScreenY = radar_y + (radar_h / 2) + int(ay / range * float(125));
		int size = g_CVars.Radar.w;
		size -= 10;

		if (ScreenX < radar_x - size) ScreenX = radar_x - size + 5;
		else if (ScreenX > radar_x + size) ScreenX = radar_x + size - 5;

		if (ScreenY < radar_y - size) ScreenY = radar_y - size + 5;
		else if (ScreenY > radar_y + size) ScreenY = radar_y + size - 5;

		g_Drawing.FilledRect(ScreenX - 3, ScreenY - 1, 7, 3, Color::Black());
		g_Drawing.FilledRect(ScreenX - 1, ScreenY - 3, 3, 7, Color::Black());

		g_Drawing.FilledRect(ScreenX - 2, ScreenY, 5, 1, colour);
		g_Drawing.FilledRect(ScreenX, ScreenY - 2, 1, 5, colour);;

  //g_Drawing.Circle(ScreenX + 1, ScreenY + 1, 4, 100, colour);
	}
}

void GUI::ColorSchemes()
{
	if (g_CVars.Colors.Scheme == 1)
	{
		

		g_CVars.Colors.gui_fill = Color(40, 40, 40, 245);
		g_CVars.Colors.gui_fill2 = Color(100, 100, 100, 220);
		g_CVars.Colors.gui_outline = Color(g_CVars.Visuals.ESP.GuiRed, g_CVars.Visuals.ESP.GuiGreen, g_CVars.Visuals.ESP.GuiBlue, g_CVars.Visuals.ESP.GuiAlpha);
		g_CVars.Colors.gui_outline2 = Color(g_CVars.Visuals.ESP.GuiRed, g_CVars.Visuals.ESP.GuiGreen, g_CVars.Visuals.ESP.GuiBlue, g_CVars.Visuals.ESP.GuiAlpha);
		g_CVars.Colors.gui_sections = Color(g_CVars.Visuals.ESP.GuiRed, g_CVars.Visuals.ESP.GuiGreen, g_CVars.Visuals.ESP.GuiBlue, g_CVars.Visuals.ESP.GuiAlpha);
		g_CVars.Colors.inside_fill = Color(40, 40, 40, 192);
		g_CVars.Colors.inside_outline = Color(g_CVars.Visuals.ESP.GuiRed, g_CVars.Visuals.ESP.GuiGreen, g_CVars.Visuals.ESP.GuiBlue, g_CVars.Visuals.ESP.GuiAlpha);

		g_CVars.Colors.tabs_fill = Color(110, 110, 110, 200);
		g_CVars.Colors.tabs_outline = Color(30, 30, 30, 200);

		g_CVars.Colors.radar_fill = Color(40, 40, 40, 245);
		g_CVars.Colors.radar_fill2 = Color(100, 100, 100, 220);
		g_CVars.Colors.radar_outline = Color(60, 60, 60, 255);
		g_CVars.Colors.radar_outline2 = Color::Black();
		g_CVars.Colors.radar_inside_fill = Color(50, 50, 50, 192);
		g_CVars.Colors.radar_inside_outline = Color(60, 60, 60, 255);
		g_CVars.Colors.radar_separator = Color(70, 70, 70, 192);

		g_CVars.Colors.maincolor = Color(g_CVars.Visuals.ESP.GuiRed, g_CVars.Visuals.ESP.GuiGreen, g_CVars.Visuals.ESP.GuiBlue, g_CVars.Visuals.ESP.GuiAlpha);
		g_CVars.Colors.maincolorfade = Color(g_CVars.Visuals.ESP.GuiRed, g_CVars.Visuals.ESP.GuiGreen, g_CVars.Visuals.ESP.GuiBlue, g_CVars.Visuals.ESP.GuiAlpha);
		g_CVars.Colors.mouseoutline = Color::Black();
	}
	else if (g_CVars.Colors.Scheme == 2)
	{
		g_CVars.Colors.gui_fill = Color(215, 215, 215, 220);
		g_CVars.Colors.gui_fill2 = Color(150, 150, 150, 220);
		g_CVars.Colors.gui_outline = Color(195, 195, 195, 255);
		g_CVars.Colors.gui_outline2 = Color(60, 60, 60, 200);
		g_CVars.Colors.gui_sections = Color(90, 90, 90, 128);
		g_CVars.Colors.inside_fill = Color(170, 170, 170, 200);
		g_CVars.Colors.inside_outline = Color(60, 60, 60, 255);

		g_CVars.Colors.tabs_fill = Color(125, 125, 125, 200);
		g_CVars.Colors.tabs_outline = Color(90, 90, 90, 200);

		g_CVars.Colors.radar_fill = Color(215, 215, 215, 220);
		g_CVars.Colors.radar_fill2 = Color(150, 150, 150, 220);
		g_CVars.Colors.radar_outline = Color(195, 195, 195, 255);
		g_CVars.Colors.radar_outline2 = Color(60, 60, 60, 200);
		g_CVars.Colors.radar_inside_fill = Color(170, 170, 170, 200);
		g_CVars.Colors.radar_inside_outline = Color(60, 60, 60, 255);
		g_CVars.Colors.radar_separator = Color(70, 70, 70, 192);

		g_CVars.Colors.maincolor = Color::CyanBlue();
		g_CVars.Colors.maincolorfade = Color(0, 170, 85, 255);
		g_CVars.Colors.mouseoutline = Color(60, 60, 60, 200);
	}
}

void GUI::Draw()
{
	ColorSchemes();

	if (g_pEngineClient->IsInGame() && g_CVars.Visuals.Radar) Radar(g_CVars.Radar.x, g_CVars.Radar.y, g_CVars.Radar.w, g_CVars.Radar.h);

	if (GetAsyncKeyState(VK_INSERT) & 1) bMouse = !bMouse;
	if (!bMouse) return;

	g_Stuff.Mouse.Wrapper();

	if (g_CVars.Miscellaneous.Load)
	{
		g_Config.Load();
		g_CVars.Miscellaneous.Load = false;
	}

	if (g_CVars.Miscellaneous.Save)
	{
		g_Config.Save();
		g_CVars.Miscellaneous.Save = false;
	}

	Menu(g_CVars.Menu.x, g_CVars.Menu.y, g_CVars.Menu.w, g_CVars.Menu.h);
	g_Stuff.Mouse.Draw(g_CVars.Colors.maincolor, g_CVars.Colors.mouseoutline);

	if (g_CVars.Radar.x < 0) g_CVars.Radar.x = 0;
	if (g_CVars.Radar.y < 0) g_CVars.Radar.y = 0;
	int radarx = screen_x - g_CVars.Radar.h;
	int radary = screen_y - g_CVars.Radar.w;
	if (g_CVars.Radar.x > radarx) g_CVars.Radar.x = radarx;
	if (g_CVars.Radar.y > radary) g_CVars.Radar.y = radary;

	if (g_CVars.Menu.x < 0) g_CVars.Menu.x = 0;
	if (g_CVars.Menu.y < 0) g_CVars.Menu.y = 0;
	int menux = screen_x - g_CVars.Menu.w;
	int menuy = screen_y - g_CVars.Menu.h;
	if (g_CVars.Menu.x > menux) g_CVars.Menu.x = menux;
	if (g_CVars.Menu.y > menuy) g_CVars.Menu.y = menuy;
}