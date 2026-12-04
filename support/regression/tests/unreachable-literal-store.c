/* unreachable-literal-store.c
   Tests dead code elimination of unreachable stores through a pointer to an
   object, a pointer parameter, and a literal address.
 */

#include <testfwk.h>

typedef struct Sprite
{
  signed char speedX;
  signed char speedY;
} Sprite;

typedef struct Player
{
  Sprite sprite;
} Player;

Player player;

/* In the three functions below, adding 1 to a negative value can never exceed
   zero, making the nested "> 0" store unreachable. */

void
slowPlayer (void)
{
  Sprite *p_sprite = &(player.sprite);

  if (p_sprite->speedY < 0)
    {
      p_sprite->speedY += 1;

      if (p_sprite->speedY > 0)
        p_sprite->speedY = 0;
    }
  else
    {
      p_sprite->speedY -= 1;

      if (p_sprite->speedY < 0)
        p_sprite->speedY = 0;
    }
}

void
slowSprite (Sprite *p_sprite)
{
  if (p_sprite->speedY < 0)
    {
      p_sprite->speedY += 1;

      if (p_sprite->speedY > 0)
        p_sprite->speedY = 0;
    }
  else
    {
      p_sprite->speedY -= 1;

      if (p_sprite->speedY < 0)
        p_sprite->speedY = 0;
    }
}

signed char
slowValue (signed char speed)
{
  if (speed < 0)
    {
      speed += 1;

      if (speed > 0)
        *(signed char *)0x20 = speed;
    }
  return speed;
}

static signed char
viaObject (signed char speed)
{
  player.sprite.speedX = 77;
  player.sprite.speedY = speed;
  slowPlayer ();
  ASSERT (player.sprite.speedX == 77);
  return player.sprite.speedY;
}

static signed char
viaParameter (signed char speed)
{
  Sprite sprite;

  sprite.speedX = 77;
  sprite.speedY = speed;
  slowSprite (&sprite);
  ASSERT (sprite.speedX == 77);
  return sprite.speedY;
}

void
testObject (void)
{
  ASSERT (viaObject (-128) == -127);
  ASSERT (viaObject (-5) == -4);
  ASSERT (viaObject (-1) == 0);
  ASSERT (viaObject (0) == 0);
  ASSERT (viaObject (1) == 0);
  ASSERT (viaObject (5) == 4);
  ASSERT (viaObject (127) == 126);
}

void
testParameter (void)
{
  ASSERT (viaParameter (-128) == -127);
  ASSERT (viaParameter (-5) == -4);
  ASSERT (viaParameter (-1) == 0);
  ASSERT (viaParameter (0) == 0);
  ASSERT (viaParameter (1) == 0);
  ASSERT (viaParameter (5) == 4);
  ASSERT (viaParameter (127) == 126);
}

void
testLiteralAddress (void)
{
  ASSERT (slowValue (-128) == -127);
  ASSERT (slowValue (-5) == -4);
  ASSERT (slowValue (-1) == 0);
  ASSERT (slowValue (0) == 0);
  ASSERT (slowValue (5) == 5);
}
