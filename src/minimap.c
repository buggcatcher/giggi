# include "../inc/cub3d.h"

void put_px(t_game *g, int x, int y, int color)
{
    if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
		return;

    mlx_pixel_put(g->mlx, g->win, x, y, color);
}

static void fill_tile(t_game *g, int x0, int y0, int color)
{
  int x;
  int y;

  y = 0;
  while (y < MINIMAP_TILE_SIZE)
  {
    x = 0;
    while (x < MINIMAP_TILE_SIZE)
    {
      put_px(g, x0 + x, y0 + y, color);
      x++;
    }
    y++;
  }
}

static char bounds_check(char **map, int y, int x)
{
	int row_len;
    if (y < 0 || x < 0)
		return ' ';
    if (!map || !map[y])
		return ' ';
    row_len = (int)ft_strlen(map[y]);
    if (x >= row_len)
		return ' ';
    return map[y][x];
}

static void draw_borders(t_game *g, int cx, int cy)
{
    int x0;
    int y0;
    int x1;
    int y1;

	x0 = cx * MINIMAP_TILE_SIZE;
	y0 = cy * MINIMAP_TILE_SIZE;
	x1 = x0 + MINIMAP_TILE_SIZE;
	y1 = y0 + MINIMAP_TILE_SIZE;

	// aggiungi una funzione ausiliaria per tutte le variabili

	char up;
    char down;
    char left;
    char right;

	up = bounds_check(g->map, cy - 1, cx);
	down = bounds_check(g->map, cy + 1, cx);
	left = bounds_check(g->map, cy, cx - 1);
	right = bounds_check(g->map, cy, cx + 1);

    if (up == '0' || is_spawn(up))
		draw_h_edge(g, x0, y0, GREEN);
    if (down == '0' || is_spawn(down))
		draw_h_edge(g, x0, y1 - MINIMAP_WALL_THICKNESS, GREEN);
    if (left == '0' || is_spawn(left))
		draw_v_edge(g, x0, y0, GREEN);
    if (right == '0' || is_spawn(right))
		draw_v_edge(g, x1 - MINIMAP_WALL_THICKNESS, y0, GREEN);
}

void  draw_minimap(t_game *game)
{
	int row_len;
	int x;
	int y;
	char c;

	if (!game || !game->map)
		return;

	y = 0;
	while (game->map[y])
	{
		row_len = (int)ft_strlen(game->map[y]);
		x = 0;
		while (x < row_len)
		{
			c = game->map[y][x];
      if (c == '1' || c == ' ')
      {
        fill_tile(game, x * MINIMAP_TILE_SIZE, y * MINIMAP_TILE_SIZE, MINIMAP_WALL_FILL_COLOR);
        if (c == '1')
          draw_borders(game, x, y);
      }
			x++;
		}
		y++;
	}
}