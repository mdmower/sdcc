/* unreachable-literal-store.c
   Dead code elimination removed a store through a pointer from an unreachable
   block and kept the store in the use set of the pointer. The next pass of
   generalized constant propagation then failed an assertion in the compiler.
   For a store through a literal address, dead code elimination stopped with
   an internal error.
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

/* In each function the second comparison of the first branch is always
   false, and the store after it is unreachable. */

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
