# ECE 312 - Lab 6 Write-Up

**Name:** George Adamopoulos
**EID:** ga23569
**Date:** 12/07/2025

---

## 1. Design Decisions (3-4 sentences)

Briefly describe your key design choices and rationale:

- **Overall implementations:** How did you make use of object-oriented concepts in your decision?  Specifically, how did you use inheritance and polymorphism (if you did) and how did it help or complicate the design over using a language like C?  Draw a diagram showing the classes you used and their relationships to each other (subclass to superclass relationships specifically.) 


By using inheritence in the development of classes like the Monster class and the Character class, I was able to expand them into subclasses like Player from Character and Goblin, Skeleton, and Dragon from monster. It made it much easier than having to create new structs or other variables like i'd have to if I was completing the project in C, when I could resuse methods from pre-existing classes in c++. Another object-oriented concept I used was when I overrode methods like calculateDamage() and displayStats() to incorporate specifics from whichever class I was overriding it for. Aside from that, I also managed commands such as attacking and looting by using polymporphism.

Diagram:
- Superclass: Character
    - Subclass 1: Player
    - Subclass 2: Monster
        - Subclass 1: Goblin
        - Subclass 2: Skeleton
        - Subclass 3: Dragon
- Superclass: Item
    - Subclass 1: Weapon
    - Subclass 2: Armor
    - Subclass 3: Consumable



- **Memory management:** What strategy did you use to avoid leaks? Any particular challenges?

    The TODOs helped enough to avoid leaks by transferring ownership of items such as consumables and weapons from rooms to the user's inventory. When it is out of scope, the player's destructor deletes everything in the inventory and helps avoid leaks. A general strategy that I also used was to add outputs in each destructor to make sure items were being destroyed in specific moments as they went out of scope. That, aside from running valgrind on VScode, helped me avoid memory leaks. The biggest challenge was just making sure that items were being transferred rather than just pointed to by two different things. This was simply solved by following TODOs.

---


## 2. Testing & Debugging (2-3 sentences)

Describe your testing process and any major bugs you encountered:

- **Testing approach:** What was your strategy beyond running `make test`?
I created a test file called test-character.cpp which helped me test each class and method as soon as I essentially finished it. This helped because rather than running the entire game, I was able to test each class, make sure that each class's destructors worked, and that each overriden method (displayStats(), etc) was working as intended.

- **Most difficult bug:** What was the hardest bug to find/fix and how did you solve it?
    The toughest bug was when I was parsing the command that the user was trying to call. For example, when they were trying to use a consumable, they would type something like "use health potion", but my original parsing had "use" as the command and " potion" as the object, which was failing in the lookups because there was that leading space. I just had to trim the leading space in order to be able to use command look ups.

---

## 3. Implementation Challenges (2-3 sentences)

Which TODOs were most challenging and why?

1. **Hardest TODO:** 
    The hardest TODO for me was probably processCommand, because it took a lot of time to debug in order to realize the bug I had (as mentioned above). It took many print statements in order to find where it was not working, since it was just outputting Item doesnt exist for each case. In general, It took the most time out of other TODOs, since this one was also a base which was needed before more testing could be done.

2. **Most time-consuming:** 
    Aside from processCommand and the time it took to debug, I also took a lot of time to figure out the combat method, since that one required a lot of back and forth between testing. More specifically, I had to make sure that each test case within combat worked, such as fleeing, using each item, and attacking. Some notable changes I made were adding a continue after misspelling an item, so that the monster didnt attack when we didnt even use an item correctly, as well as formatting changes.


3. **Most interesting:** 
    The most interesting was probably initializeWorld() in game.cpp, because that allowed me to experiment with world-building as well as with item generation within rooms. This was the first time I had control over how a game really could be played, and allowed for a lot of creativity and uniqueness.

---


## 4. Reflection (1-2 sentences)

What was the most valuable lesson from this lab?
    The most valuable lesson I learned from this lab, aside from general c++ knowledge, was probably about inheritence. The various classes and subclasses that we made were a perfect example of children classes and how the different access levels work. I learned from my mistakes during this lab when I would try to access private variables, and have to go back multiple times to use the getter methods.

---

## Submission Checklist 

- [ ] All functionality completed
- [ ] `make test` passes with no failures
- [ ] `make valgrind` shows no memory leaks
- [ ] Game fully functional 
- [ ] Code compiles without warnings (`-Wall -Wextra`)
- [ ] This write-up completed
- [ ] Optional Bonus attempted? (Yes/No): No
