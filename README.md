# Timber!!! Enhanced – C++/SFML Arcade Game with Custom Art
This is a clone of the Timber game that I did while following through the book "Beginning C++ Game Programming" by John Horton. I adapted the code for SFML 3.0.2 and added many features of my liking. I also drew my own "art", only the audio files are free resources I got from specialized websites. The code keeps itself to the level of the first project from the book since I did it to learn C++, so no fancy features (not even OOP). 

### Added Features
- 🐝 The bee has animation and sound, and changes direction randomly.
- 🪵 The chopped log path respects Physics.
- 😂 There is a random chance Wilhelm scream will play when player dies.
- 🌫️ There is now fog on ground level.
- ⏰ A fake bar was used to prevent the time bar growing too much.
- 💡 Visual feedback added to the bar (green -> yellow -> red).
- 🔥 A minimal (2 sprites) animation of the player character instead of just the axe, as it is done in the book.
- 🛠️ Many other technical things added to the code or done differently from the book.
- 🐛 Brand-new bugs for extra challenge.
  
### You can watch it at
[A Simple Linux Game with SFML and C++]( to do )  

### How it looks
![Screenshot](graphics/Screenshot.png)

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
- I, for drawing all the graphic assets (sorry)
- Thanks to the Krita project for their amazing work: https://krita.org 

### License
GPLv2
