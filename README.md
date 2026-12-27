So lets make a game about some samurai frogs, shouldn't we?

This is the game I'm planing to work for the next few weeks in terra. It is a game about a warrior frog made in c using raylib!

![MainMenu](readme_imgs/MainMenu.png)

## Getting the game

You can get the latest release from [here](https://github.com/andresitoWeboFrito/aFrogsTale/releases/tag/week9)
Inside it is an .tar.gz file with the executables and the required game assets (sprites and maps folders)

## Compiling
### Compiling the raylib library
This step is a bit of a pain, but it is well described here:
[Install raylib for linux](https://github.com/raysan5/raylib/wiki/Working-on-GNU-Linux)

### Compiling and playing the game

Once you have compiled (and installed) the raylib library you can use the provided Makefile to compile the game.
The following commands are available:
- make: (or make all) compiles the game
- make clean: deletes the objects files (.o)
- make fclean: deletes the executable (aFrogsTale) and the object files (.o)
- make re: performs fclean and the recompiles everything

## Playing

From week 9 release on wards, the game features a Main Title screen. In this scren you can use the left and right arrows to select a "mode" and press the 'ENTER' key to select it.
At the moment only the play game is available. The Map Generator will take you to an empty page.

The game can be played by launching the linux executable with ```./aFrogsTale ```
- Use WASD keys to move our samurai frog.
- Use the Space key to attack at the enemies.
- Enemies hurt you if you touch them, be careful!
- Close the game by pressing Esc or the 'x' button on the window
- Collect all the coins and head to the door to win the game!

The games reads and loads the map called "default.map" in the maps folder. Feel free to play with it :)

Ps: Now you can directly load your own game map by passing its path when executing the game like this: ``` ./aFrogsTale "path/to/your/map" ``` If you don't provide any map, the default one will be loaded.

Go and have some fun!



## Map Generator
# EDIT THIS!!!

From week's 7 release on there is also a map generator included!

The plan is to be able to generate the maps directly from the main menu of the game (once it exists)

As of now you can find it attached to the release. Its code lives in the `mapGenerator/` folder.
Go and check it out!

### Executing the map generator

To execute the generator just run the `./mapGenerator <mapWidth> <mapHeight>`. It expects to receive the width and height of the map as arguments.

For a map with width 7 and height 10 it would be then `./mapGenerator 7 10`

The generated map will be called `generated.map`. You can play your freshly created map by passing it to the aFrogsTale executable like this: `./aFrogsTale generated.map`
Have fun! :)

## Some Screenshots of the game
Here you can see some screenshots of how the game looks.

We have a normal run of the first map: ![Default Map](readme_imgs/DefaultMap.png)

And this is the map after killing the enemies and collecting the coins ![Default Map Finished](readme_imgs/DefaultMapFinished.png)


And this are the game over and you won screens:
![Game Over Screen](readme_imgs/GameOverScreen.png)
![You Won Screen](readme_imgs/YouWonScreen.png)

