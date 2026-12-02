# TODO

- Recode how sprites r animated cause rn it's a mess with timers
  for this I was considering making an AnimateSprite function in the SpriteRenderer, it'd take (SpriteSheet &sheet, int startRow, int endRow, int startCol, int endCol, float timePerSprite).
  issue with that is, i have no clue how I'd specify whether to start at a column or row. i think im gonna go with the approach of startRow -> endRow, +1 col, repeat until endCol. I think that makes sense yeah.
  I wonder if that means I can refractor DrawSprite as well, now AnimateSprite can pass the sprite directly.. probably not tho I think I'd rather have DrawSprite double as a function used by AnimateSprite but also standalone.

- Add effects like explosion
  no clue how this is gonna go but hopefully it'll be easier after i can animate sprites. not sure if i should pass the sprite sheet of the effect or have the effects file know sprites from name.
  i think sprites from name would be redundant because GrabSprite already knows sprite sheets from names, so I'll probably just pass GrabSprite("EffectName") to the effects.
  that does leave the question though, how am i gonna pass how long each sprite stays for to an effect? i think a dictionary in Effects like [Explosion: 0.4f] works fine, so that timings for the same effect r easily manageable and not copy pasted. so PlayEffect(SpriteSheet &effectSheet, std::string effectName) should work for this effect. haha, effect, get it? ugh.

- Normalize velocity vector
