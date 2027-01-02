# Zeland
Zeland ([its design](design.md)): a small young game, smooth land to wander in third person. Room to try things.
Its reference is Lil Gator Game: few restrictions on how you move, many toys to play with.

**Contents:** [The base](#the-base) · [Add-ons](#add-ons) · [The land](#the-land) · [Decided](#decided) · [Reference](#reference) · [Bugs](#bugs)

## The base
Walking, running, turning, jumping and the camera, right before anything's put on top.
- its character is a placeholder: capsules on a skeleton (`spawn_capsule_body`, src/bones/ins/capsule_body.c), so it steps, balances,
  braces and uses its hands as any body does ([bones.md](https://github.com/deus0/zox/blob/master/doc/modules/bones.md)). Its shape is one table to change
- the action button (left click, RT, the touch attack button) picks up the rock ahead, or puts down what it holds
- the feel is judged by eye: `--record` makes a video of any test that draws ([tests.md](https://github.com/deus0/zox/blob/master/doc/engine/tests.md)); numbers by tst
  `zeland_feel` (flat at 60 and 15 frames a second, slopes and jumps at 60, 30 and 15), and `bash bsh/tour.sh` films it played by a list of keys
  (`bash bsh/tour.sh body` from close by, how its body moves)
- how it moves and its camera is numbers in [src/set/feel.c](../src/set/feel.c), the mechanics are the engine's
- its player on its own feet, moved by its legs as npcs near by are ([feet](https://github.com/deus0/zox/blob/master/doc/plans/feet.md)): tried, it
  turns wide and can't run yet

## Add-ons
Each its own state over the base movement, which stays as it is without them.
- **Climbing**: any steep land, walked up as walking is, hands and feet on it. The hands' wall probe (`SurfaceProbe`) answers on
  smooth land already
- **Gliding**: jumping again in the air opens it; slow to fall, turned by the stick, let go to drop
- **Sliding**: down a slope on something (a shield, a crate lid): the slope's pull, little grip, steered by leaning
- **Stamina**, if climbing and gliding need a limit: full again the moment it lands
- **Ragdoll** for fun, on a button: bodies go limp already (`Limp`)
- **Mesh colliders**: a rock collides as a box round it now, so it rests on its box's corners and not its own faces. A convex hull
  of its mesh would do for rocks ([colliders](https://github.com/deus0/zox/blob/master/doc/modules/colliders.md))
- **More to do with rocks**: throwing, stacking, rolling downhill

- **Crossing the sea**: islands go on for ever (plains, hills and mountains, made as you near them) but there's only walking to them over the sea bed. A boat, swimming or a long glide
- **More for the folk to do**: they stroll near home and say a few lines each. Things they want, and remember
- **Animal kinds**: one's a table of capsules ([src/folk/animals.c](../src/folk/animals.c)), a neighbour a line in [people.c](../src/folk/people.c)

## The land
What grows on a chunk comes with it, by the land's seed and where it is ([src/wild/grow.c](../src/wild/grow.c)): it's the same when you're back. Pictures: `bash bsh/trees.sh` of the land, `bash bsh/life.sh` of who's on it.

What's on the island to see, after A Short Hike's: flat colours in big pixels, olive and yellow greens against orange paths and teal
water, shadows warm and never black. Colour Grading and Pixelation are on ([rendering.md](https://github.com/deus0/zox/blob/master/doc/modules/rendering.md#colour-grading)).
- **Trees**: climbed. Made by node graphs, bark and leaves too ([src/res/graphs](../src/res/graphs)), three kinds in a few shapes each, drawn as copies. Their trunks are solid to who walks, loose rocks still roll through them
- **Bushes and tufts of grass**, beside the daisies, tulips and bluebells there are: small bright spots (yellow, white) to break up the green
- **Ground**: blended from four textures, `src/res/graphs/textures` (meadow, beach, crag, firn), where each lies in [src/set/land.c](../src/set/land.c). More kinds of grass next
- **Paths**: trodden orange earth that leads the eye from the start to the peak
- **Rivers, a lake and a waterfall**, as its sea is ([how](https://github.com/deus0/zox/blob/master/doc/engine/shaders.md#water)): teal, a pale line where water meets land, white foam where it falls
- **Bridges**: planks over the rivers, on the paths
- **Cliffs and big boulders**: pale pinkish rock with drawn cracks, to climb and glide from
- **Trails in the air**: thin white lines behind a glide, and leaves or birds that show the wind
- **Places to find**: a camp, a hut, a lookout, a few others to talk to
- **Weather and time of day**: each its own grade on the camera, eased from one to the next

## Decided
- its character is chibi, between Lil Gator Game, A Short Hike and Animal Crossing: a sphere head, a capsule body, capsule arms and
  legs, on the same skeleton as zoxel's (decided 2026-12-26)
- the action button picks up what's ahead and puts it down; few actions, little game code (decided 2026-12-26)

## Reference
What its makers said:
- few restrictions on movement, many toys; stamina refills as you land; walking and climbing are blended as one; the head lags
  and the body leans by code over the walk; a big head and arms make small moves read; anything that wobbles is a chain of
  bones each with its own physics ([Game Developer](https://gamedeveloper.com/design/the-exaggerated-animations-and-tottering-wobble-bones-of-lil-gator-game))
- Breath of the Wild inspired the play, A Short Hike the style ([Fanatical](https://www.fanatical.com/en/blog/fanatical-interview-with-megawobble))
- nothing found on its camera, or how its climbing, gliding and sliding are tuned

## Bugs
- a boulder carried uphill rubs along the slope: held under its shoulders, the land ahead's higher than that (tst zeland_rocks, islands 1, 2, 3 and 666)
- the camera comes in close past trees
