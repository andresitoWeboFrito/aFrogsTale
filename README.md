So lets make a game about some samurai frogs, shouldn't we?

This is the game I'm planing to work for the next few weeks in terra. It is a game about a warrior frog made in c using raylib!

![MainMenu](readme_imgs/MainMenu.png)

## Getting the game

You can get the latest release from [here](https://github.com/andresitoWeboFrito/aFrogsTale/releases/tag/week10)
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

## The actual game
### Playing

From week 9 release on wards, the game features a Main Title screen. In this scren you can use the left and right arrows to select a "mode" and press the 'ENTER' key to select it.

The game can be played by launching the linux executable with ```./aFrogsTale ```
- Use WASD keys to move our samurai frog.
- Use the Space key to attack at the enemies.
- Enemies hurt you if you touch them, be careful!
- Close the game by pressing Esc or the 'x' button on the window
- Collect all the coins and head to the door to win the game!

The games reads and loads the map called "default.map" in the maps folder. Feel free to play with it :)

Ps: Now you can directly load your own game map by passing its path when executing the game like this: ``` ./aFrogsTale "path/to/your/map" ``` If you don't provide any map, the default one will be loaded.

Go and have some fun!

### Map Generator

From week's 7 release on there is also a map generator included! From week 10 release on, the map generator is included in the main executable, by selecting the "Map Generator" option on the main screen

Its screen is currently not working, there you get asked to use the terminal to input the required data.
After your map is generated you will be asked if you want to play it!

Go and check it out!

The generated map will be called `generated.map`. And will be place upon the maps/generated/ folder.
You can also play your freshly created map later by passing it to the aFrogsTale executable like this: `./aFrogsTale maps/generated/generated.map`
Have fun! :)

PS: a quick note, if you select a really small map, it might happen that on the higher difficulties the resulting map is not playable because it misses some required items (mainly the player or the door)
That happens because the map generator is not super constrained and it is running some random numbers to decide what to put in each tile. Choose a bigger grid, or an easier difficulty and it should be fixed :)


## Some Screenshots of the game
Here you can see some screenshots of how the game looks.

We have a normal run of the first map: ![Default Map](readme_imgs/DefaultMap.png)

And this is the map after killing the enemies and collecting the coins ![Default Map Finished](readme_imgs/DefaultMapFinished.png)


And this are the game over and you won screens:
![Game Over Screen](readme_imgs/GameOverScreen.png)
![You Won Screen](readme_imgs/YouWonScreen.png)

