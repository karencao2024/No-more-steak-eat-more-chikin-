# Game Design Document

## Section 0: Summary
### Title: 
No More Steak, Eat More Chicken
### Team members: 
Aruesha Srivastava, Grace To, Karen Cao 
### Concept statement: 
“No More Steak, Eat More Chicken” is a platformer game where you play as a rebellious cow escaping your deadly fate on the farm. Dodge bullets, jump over spikes, and avoid angry farmers as you make your escape towards the safety of your own house. 

## Section 1: Gameplay
Our game “No More Steak, Eat More Chicken” utilizes the player, a cow, which starts off at the bottom left corner of the screen and has to go through various obstacles to reach the end, its wife, and win the game. The concept is based on a cow escaping a farm, with opponent farmers integrated throughout the game as shooters, stationary obstacles, and moving at the cow. The game progresses with the player needing to reach the top right corner of the screen and escape by passing through and avoiding obstacles (bullets, spikes, farmers), and not falling off the platforms. The player wins if they reach the top right corner of the screen (the wife) and loses if they use up all of their hearts located in a health bar. The player starts with a total of 5 hearts, and they progressively lose hearts as they collide with obstacles or fall off platforms. If the cow falls off a platform, it will respawn at the beginning and get the chance to try again.

The keyboard will be the controller and main outlet for the user to interact with the game. The arrow keys will move the cow left and right and the space bar will allow the cow to jump. The mouse and tongue will not be needed in the game. We will be using our own sprites for the graphics which will include the user’s cow and the enemy farmers. For bullets and platforms, we will use polygons like rectangles. Our game will incorporate the physics engine by emulating realistic jumps with the gravity force and landing on platforms. We will also incorporate collision detection between the cow and its enemy, enemy bullets, and spikes. 


## Section 2: Feature Set
### Priority 1:
- Aruesha: Draw graphics/sprites for the player (cow), background/setting (platforms), and obstacles (bullets, stakes, farmers), 
- Karen: Create function for collision detection between the cow and obstacles 
- Grace: Implement background physics (interaction between player and platforms/player and ground) 

### Priority 2:
- Karen: Implement farmer movement back and forth across the platform 
- Grace: Implement cow jumps with gravity force, including double jumps (key handling with space bar)
- Aruesha: Implement cow movement with constant velocity (key handling with left and right arrow keys) 

### Priority 3:
- Karen: Implement a farmer randomly spawning in certain intervals
- Aruesha: Implement health bar for player (decrease number of hearts when touching an obstacle, should end game when hearts are out)
- Grace: Implement a stationary farmer shooting bullets 

### Priority 4:
- Aruesha: Implement end screen changes, with graphics
- Karen: Implement “MOOve outta my way” or just “MOO” sound effects
- Karen: Draw the end scene (cows kissing and with their calf living happily forever after, yipee!)
- Grace: The respawn cow to the beginning if the player falls off a platform (only if there are hearts left)


## Section 3: Timeline
Our timeline includes checkpoints where the team will ensure priorities are finished, with the final checkpoint required to have a functioning game:
1. [May 17th – May 15th, 2025]: Priority 1 features work period

2. Priority 1 Checkpoint [May 25th, 2025]: Features designated as priority 1 must be completed by each team member
> - Aruesha: Draw graphics/sprites for the player (cow), background/setting (platforms), and obstacles (bullets, stakes, farmers) 
> - Karen: Create a function for collision detection between the cow and obstacles 
> - Grace: Implement background physics (interaction between player and platforms/player and ground) 

3. [May 25th – June 1st, 2025]: Priority 2 features work period

4. Priority 2 Checkpoint [June 1st, 2025]: Features designated as priority 2 must be completed by each team member
> - Karen: Implement the farmer movement back and forth across the platform 
> - Grace: Implement cow jumps with gravity force, including double jumps (key handling with space bar)
> - Aruesha: Implement cow movement with constant velocity (key handling with left and right arrow keys) 

5. [June 1st – June 5th, 2025]: Priority 3 & 4 features work period

6. Priorities 3 & 4 Checkpoint [June 5th, 2025]: Features designated as priority 3 & 4 must be completed by each team member
> - Karen: Implement farmer randomly spawning in certain intervals; Implement “MOOve outta my way” or just “MOO” sound effects; Draw the end scene (cows kissing and with their calf living happily forever after, yipee!)
> - Aruesha: Implement health bar for player (decrease number of hearts when touched by an obstacle, should end game when hearts are out); Implement end screen changes, with graphics
> - Grace: Implement stationary farmer shooting bullets; Respawn the cow to the beginning if the player falls off a platform (only if there are hearts left)

7. [June 5th – June 8th, 2025]: Game finalization work period

8. Final Game Checkpoint [June 8th, 2025]: Full game finished.


## Section 4: Disaster Recovery
### Grace:
For the background, I would simplify the interactions by not including certain obstacles like stakes and only having stationary farmer obstacles. Additionally, I would only implement single jumps instead of double and triple ones, and wouldn’t include the respawning and just have the player die instead. 

### Karen:
To recover from falling behind, I could reduce the complexity of some of my assigned features. For example, if I can’t seem to get the farmer moving back and forth or spawn randomly, I can just have them stationary and present the entire game for the cow to jump over or avoid. For collisions and challenges for the cow, I will prioritize having bullets but can remove the spikes or forks if necessary.

### Aruesha:
My method for disaster recovery in case I fall behind is that for the graphics, I could reduce the complexity into simple polygon structures with limited detail. For the health bar, instead of incorporating a complex hearts format, I would simplify it into a points system (for example, the cow starts with 5 points), and the number would be listed on the side and count down as the cow gets shot, falls off a platform, etc. For the win/lose screens, instead of creating a separate screen, I could just ensure that once the game ends, it outputs a text with “You Won!” or “You lost!”. If I get stuck, I will make sure to attend office hours and consult TAs and other staff about how to best implement features.

Overall, as a group, for disaster recovery, we are dedicated to setting up times to meet frequently as needed to ensure every member of the group is on track and able to pace themselves reasonably according to the timeline for the game project.

