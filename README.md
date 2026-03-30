# MouseCatGame

This is a short simulation for a simple mouse and cat game with an added twist of a decoy mechanic. The game rules are simple:

1. The mouse has three lives
2. When the mouse is caught by the cat and lives are still remaining, positions are reset back to the original positions
3. The mouse has a decoy it deploys when the cat gets close, it has a 10 turn cooldown and the decoy stays alive for 6 turns
4. The decoy taunts the cat, making the cat chase it instead until it has been caught or expired
5. The mouse wins if all of the food has been collected
6. The cat wins if all of the mouse's lives are exhausted

The games takes into account seeds for different "random" mazes, allowing for different simulation outcomes.