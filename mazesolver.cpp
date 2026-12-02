#include <iostream>
#include <vector>
#include <stack>
#include <random>

// struct definitions
struct cell
{
    int row;
    int col;
    char display;
    bool iswall;
};

int main(void)
{
    // starting variable definitions
    std::vector<std::vector<cell>> maze(21, std::vector<cell>(21));
    // specific cell can be accessed as maze[col][row]

    std::random_device rand;
    std::mt19937 generate(rand());

    // assigns all values to each cell in the 2d array
    // they are all walls since we will carve out the maze next
    // '#' is a wall, while ' ' is an empty space to walk through
    for(int i = 0; i < 21; i++)
    {
        for(int j = 0; j < 21; j++)
        {
            maze[i][j].display = '#';
            maze[i][j].iswall = true;
            maze[i][j].row = j;
            maze[i][j].col = i;
        }
    }

    // CARVING OF THE MAZE

    std::stack<cell> carveinfo;
    carveinfo.push(maze[1][1]);

    std::vector<int> vertchangescheck{2, -2, 0, 0};
    std::vector<int> horzchangescheck{0, 0, -2, 2};
    // up down left right are what the changes represent
    while(carveinfo.size() > 0)
    {
        std::vector<cell> pushbuffer; // choose at random which to push on the stack, then clear and redo or smth idk
        for(int i = 0; i < 4; i++)
        {
            int vertindex = carveinfo.top().col + vertchangescheck[i];
            int horzindex = carveinfo.top().row + horzchangescheck[i];
            if(vertindex > 0 && vertindex < 20 && horzindex > 0 && horzindex < 20 && maze[vertindex][horzindex].iswall)
            {
                pushbuffer.push_back(maze[vertindex][horzindex]);
            }
        }
        if(pushbuffer.empty())
        {
            carveinfo.pop();
        }
        else
        {
            std::uniform_int_distribution<int> carverand(0, pushbuffer.size()-1);
            // call upon random number generator with carverand(generate)
            carveinfo.push(pushbuffer[carverand(generate)]);
            carveinfo.top().display = ' ';
            maze[carveinfo.top().col][carveinfo.top().row].display = ' '; // make edit on maze itself too not just stack copy
            carveinfo.top().iswall = false;
            maze[carveinfo.top().col][carveinfo.top().row].iswall = false; // make edit on maze itself too not just stack copy
        }
        // FIX SO THAT IT ALSO CARVES PATH INBETWEEN ROWS
        // ALSO MAKE GITHUB REPO AND PUSH ALL THIS SO FAR
        // ALSO DEVLOG
        // BUT TOMORROW
    }

    for(int i = 0; i < 21; i++)
    {
        for(int j = 0; j < 21; j++)
        {
            std::cout << maze[i][j].display << " ";
        }
        std::cout << "\n";
    }

    // end function
    return 0;
}

