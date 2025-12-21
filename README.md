# Timber!!! Enhanced – C++/SFML Arcade Game with Custom Art
**Timber!!! Enhanced** is a very simple arcade-style lumberjack game where the player chops a central tree possibly forever. Avoiding the branches gives points, otherwise the player dies. The game is not as polished as it could be, but it is intentional. I did it mostly in order to learn a bit of **C++** and game development. So the code is very close to the book's version, although I did some improvements of my own here and there. One such improvement is the migration of the code to **SFML v3.0.2**. I also added many features and changes to the code. 

### Added Features
- 🐝 The bee has animation and sound, and changes direction randomly.
- 🪵 The chopped log path is now parabolic, as it should.
- 😂 There is a random chance Wilhelm scream will play when the player dies.
- 🌫️ One of the three clouds was turned into a nice fog effect on ground level.
- ⏰ A fake time bar was used to prevent the time bar growing too much.
- 💡 Visual feedback added to the time bar (green -> yellow -> red).
- 🔥 A minimal (2 sprites) animation of the player character instead of just the axe, as it is done in the book.
- 🛠️ Many other technical things added to the code or done differently from the book.
- 🛠️ Uses Mersenne Twister for randomness.
- 🐛 Brand-new bugs for extra challenge. 
 

### How it looks
![Screenshot](graphics/Screenshot.png)

### Gameplay Video
[▶️ Watch on YouTube](https://youtu.be/Ytk4cJJ_m4Y)

### Project Goals
- Practice C++ fundamentals in a real project
- Adapt legacy code to a newer version of SFML
- Gain experience with rendering, audio, input handling, physics, and asset pipelines
- Build a complete, finished game from scratch

### Technologies
- C++
- SFML 3.0.2
- Vim
- Clang
- Linux
- Krita

### How to Build and Run
Make sure you have SFML 3.0.2 in your system and Clang or other C++ compiler. Extract the directory,
*cd* into it and use this code (Clang version):
```clang++ timber.cpp -o timber -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio```

Then to run it you may just double-click *timber* or via terminal ``./timber``.

### Credits
- John Horton's book Beginning C++ Game Programming
- Audio assets came from https://pixabay.com/ 
- Thanks to the Krita project for their amazing work: https://krita.org 
- All original artwork draw specifically for this project (P.S. I'm not an artist)


### License
GPLv2
