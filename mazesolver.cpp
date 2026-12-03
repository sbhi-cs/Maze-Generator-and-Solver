#include <iostream>
#include <vector>
#include <stack>
#include <chrono>
#include <thread>
#include <random>

// struct definitions
struct cell
{
    int row;
    int col;
    char display;
    bool iswall;
    bool isstart;
    bool isend;
    bool visited = false;
};

// function prototypes
void drawmaze(std::vector<std::vector<cell>> maze);
void carvemaze(std::vector<std::vector<cell>> &maze);

int main(void)
{
    // starting variable definitions
    std::vector<std::vector<cell>> maze(21, std::vector<cell>(21)); 
    // specific cell can be accessed as maze[col][row]
    // MAKE THIS BASED ON USER INPUT AND NOT HARDCODED AFTER IMPLEMENTING SEARCH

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
    // its all abstracted lol

    carvemaze(maze);

    // END OF CARVING

    maze[1][1].isstart = true;
    maze[1][1].display = 'S';
    maze[1][1].iswall = false;
    maze[1][1].isend = false;
    // set the top right (non edge wall) corner as the starting cell of the maze with display value 'S'

    maze[19][19].isend = true;
    maze[19][19].display = 'E';
    maze[19][19].iswall = false;
    maze[19][19].isstart = false;
    // set the bottom left (non edge wall) corner as the ending cell of the maze with display value 'E'
    // UNHARDCODE THE PREVIOUS 8 LINES WHEN INTRODUCING USER INPUT ON MAZE SIZE

    // DFS MAZE SOLVER
    std::stack<cell> currcell;
    currcell.push(maze[1][1]);

    while(currcell.top().display != 'E')
    {
        drawmaze(maze);
        std::vector<int> ymovevec{-1, 1, 0, 0};
        std::vector<int> xmovevec{0, 0, -1, 1};
        // up down left right

        std::vector<cell> movevals;
        for(int i = 0; i < 4; i++)
        {
            int vertindex = currcell.top().col + ymovevec[i]; 
            int horzindex = currcell.top().row + xmovevec[i];
            if(vertindex > 0 && vertindex < 20 && horzindex > 0 && horzindex < 20 && (maze[vertindex][horzindex].display == ' ' || maze[vertindex][horzindex].display == 'S' || maze[vertindex][horzindex].display == 'E') &&  !(maze[vertindex][horzindex].display == '#') && !maze[vertindex][horzindex].visited)
            {
                movevals.push_back(maze[vertindex][horzindex]);
            }
        }
        if(movevals.empty())
        {
            currcell.top().display = ' ';
            maze[currcell.top().col][currcell.top().row].display = ' ';
            currcell.pop();
        }
        else
        {
            std::uniform_int_distribution<int> search(0, movevals.size()-1); 
            // same as carve but for this
            int searchindex = search(generate); // and generate the number
            currcell.push(movevals[searchindex]);
            maze[currcell.top().col][currcell.top().row].display = '$';
            maze[currcell.top().col][currcell.top().row].visited = true;
        }
        std::cout << "\n\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        std::cout << "\033[2J\033[H";
    }
    

    drawmaze(maze);

    // end function
    return 0;
}

// IF FINISHED FAST, DO BFS SEARCH AND LEARN IT AND TRIAL AND ERROR AND STUFF IDK
// after that idk maybe implement raylib?
// ALSO WHY ISNT THE DEBUGGER WORKING
// OK THE DEBUGGER IS WORKING AGAIN WE ARE FINE

void drawmaze(std::vector<std::vector<cell>> maze)
{
    std::string fullmaze;
    for(int i = 0; i < 21; i++) // UNHARDCODE THIS
    {
        for(int j = 0; j < 21; j++)
        {
            if(maze[i][j].display == '$')
            {
                fullmaze += "\033[42m$ \033[0m";
            }
            else if(maze[i][j].display == '#')
            {
                fullmaze += "\033[100m# \033[0m";
            }
            else if(maze[i][j].display == ' ' && maze[i][j].visited)
            {
                fullmaze += "\033[102m  \033[0m";
            }
            else
            {
                fullmaze.push_back(maze[i][j].display);
                fullmaze.push_back(' ');
            }

        }
        fullmaze += "\n";
    }
    std::cout << fullmaze;
}

void carvemaze(std::vector<std::vector<cell>> &maze)
{
    std::random_device rand;
    std::mt19937 generate(rand());

    std::stack<cell> carveinfo;
    std::stack<cell> ogvals;
    carveinfo.push(maze[1][1]);

    std::vector<int> vertchangescheck{2, -2, 0, 0};
    std::vector<int> horzchangescheck{0, 0, -2, 2};
    // down up left right are what the changes represent

    int vertindex;
    int horzindex;
    while(carveinfo.size() > 0) // maybe abstract the while loop later?
    {
        std::vector<cell> pushbuffer; // vector of all cells around it
        std::vector<cell> ogvalvec; // vector of cells before the change
        for(int i = 0; i < 4; i++) // loops through all 4 directions that can be currently carved to
        {
            vertindex = carveinfo.top().col + vertchangescheck[i]; // saves new veritcal
            horzindex = carveinfo.top().row + horzchangescheck[i]; // saves new horizontal
            if(vertindex > 0 && vertindex < 20 && horzindex > 0 && horzindex < 20 && maze[vertindex][horzindex].iswall)
            { // if the new values are in bounds, aren't on the edge, and is a wall
                pushbuffer.push_back(maze[vertindex][horzindex]); // push new value in the buffer vec
                ogvalvec.push_back(maze[vertindex - vertchangescheck[i]][horzindex - horzchangescheck[i]]); // push old value into ogval vec
            }
        }
        if(pushbuffer.empty()) // if nothing was saved in the buffer vector (no carve allowed)
        {
            carveinfo.pop(); // pop current cell off stack to check the previous one
            if(!ogvals.empty())
            {
                ogvals.pop();
                // pop the ogval stack too if its not empty
            }
        }
        else
        {
            std::uniform_int_distribution<int> carverand(0, pushbuffer.size()-1); 
            // set an integer limit for the random number generator, so its between 0 and # of valid carve areas (inclusive)
            int carveindex = carverand(generate); // and generate the number

            carveinfo.push(pushbuffer[carveindex]);
            ogvals.push(ogvalvec[carveindex]); // push the random indexes of pushbuffer and ogvalvec into their respective stacks

            carveinfo.top().display = ' '; // edit display of carve guy on top of stack (not sure if necessary)
            maze[carveinfo.top().col][carveinfo.top().row].display = ' '; // make edit on maze itself too not just stack copy
            maze[(carveinfo.top().col + ogvals.top().col)/2][(carveinfo.top().row + ogvals.top().row)/2].display = ' '; // also the guy between new and og so it creates an actual path and not just a random jump
            
            // these 3 lines are literally the same as the previous 3 but with the iswall bool instead of display
            carveinfo.top().iswall = false;
            maze[carveinfo.top().col][carveinfo.top().row].iswall = false; // make edit on maze itself too not just stack copy
            maze[(carveinfo.top().col + ogvals.top().col)/2][(carveinfo.top().row + ogvals.top().row)/2].iswall = false;
        }
    }
}