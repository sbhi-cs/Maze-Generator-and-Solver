#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <chrono>
#include <thread>
#include <random>
#include <charconv>

// struct definitions
struct cell
{
    int row;
    int col;
    char display;
    cell *parent = nullptr; // ONLY FOR BFS
    bool iswall;
    bool isstart;
    bool isend;
    bool visited = false;
};

// function prototypes
void drawmaze(std::vector<std::vector<cell>> maze);
void carvemaze(std::vector<std::vector<cell>> &maze);
int solvemaze_dfs(std::vector<std::vector<cell>> &maze);
int solvemaze_bfs(std::vector<std::vector<cell>> &maze);
void updatedisplayvals_bfs(std::vector<std::vector<cell>> &maze);


int main(void)
{
    start:
    // starting variable definitions
    std::string numbuf;
    int collen;
    int rowlen;
    colrepeat:
    while(true)
    {
        collen = 0;
        bool check = false;
        std::cout << "How many Columns? Must be odd, and between 9 and 35: ";
        std::getline(std::cin, numbuf);
        for(size_t i = 0; i < numbuf.length(); i++)
        {
            if(numbuf[i] < '0' || numbuf[i] > '9')
            {
                check = true;
                break;
            }
            else
            {
                collen *= 10;
                collen += (numbuf[i] - '0');
                if(collen > 35)
                {
                    check = true;
                    break;
                }
            }
        }
        if(check)
        {
            continue;
        }
        break;
    }
    if((collen % 2) != 1 || collen < 9 || collen > 35)
    {
        goto colrepeat;
    }

    rowrepeat:
    while(true)
    {
        rowlen = 0;
        bool check = false;
        std::cout << "How many Rows? Must be odd, and between 9 and 35: ";
        std::getline(std::cin, numbuf);
        for(size_t i = 0; i < numbuf.length(); i++)
        {
            if(numbuf[i] < '0' || numbuf[i] > '9')
            {
                check = true;
                break;
            }
            else
            {
                rowlen *= 10;
                rowlen += (numbuf[i] - '0');
                if(rowlen > 35)
                {
                    check = true;
                    break;
                }
            }
        }
        if(check)
        {
            continue;
        }
        break;
    }
    if((rowlen % 2) != 1 || rowlen < 9 || rowlen > 35)
    {
        goto rowrepeat;
    }

    std::vector<std::vector<cell>> maze(collen, std::vector<cell>(rowlen));
    // specific cell can be accessed as maze[col][row]
    // MAKE THIS BASED ON USER INPUT AND NOT HARDCODED AFTER IMPLEMENTING SEARCH

    std::random_device rand;
    std::mt19937 generate(rand());

    // assigns all values to each cell in the 2d array
    // they are all walls since we will carve out the maze next
    // '#' is a wall, while ' ' is an empty space to walk through
    for(int i = 0; i < collen; i++)
    {
        for(int j = 0; j < rowlen; j++)
        {
            maze[i][j].display = '#';
            maze[i][j].iswall = true;
            maze[i][j].row = j;
            maze[i][j].col = i;
        }
    }

    // get input for which search to use
    std::string search;
    std::cout << "Which search to use? \nOptions: Breadth First Search (BFS), Depth First Search (DFS) \nInput D for DFS and B for BFS ";
    std::cin >> search;

     while(search.length() != 1 || (search[0] != 'd' && search[0] != 'D' && search[0] != 'b' && search[0] != 'B'))
    {
        std::cout << "Only input one character: D for DFS, and B for BFS ";
        std::cin >> search;
    }

    // CARVING OF THE MAZE
    // its all abstracted lol

    carvemaze(maze);

    // END OF CARVING

    maze[1][1].isstart = true;
    maze[1][1].display = '$';
    maze[1][1].iswall = false;
    maze[1][1].isend = false;
    // set the top right (non edge wall) corner as the starting cell of the maze with display value 'S'

    maze[collen-2][rowlen-2].isend = true;
    maze[collen-2][rowlen-2].display = 'E';
    maze[collen-2][rowlen-2].iswall = false;
    maze[collen-2][rowlen-2].isstart = false;
    // set the bottom left (non edge wall) corner as the ending cell of the maze with display value 'E'
    // UNHARDCODE THE PREVIOUS 8 LINES WHEN INTRODUCING USER INPUT ON MAZE SIZE

    int totalsteps;

    // conditionnal for each search
    if(search[0] == 'd' || search[0] == 'D')
    {
        // DFS MAZE SOLVER
        std::cout << "\033[2J\033[H";
        totalsteps = solvemaze_dfs(maze);
    }
    else if(search[0] == 'b' || search[0] == 'B')
    {
        // BFS MAZE SOLVER
        std::cout << "\033[2J\033[H";
        totalsteps = solvemaze_bfs(maze);
        std::cout << "\033[2J\033[H";
        updatedisplayvals_bfs(maze);
    }

    std::cout << "\033[2J\033[H";

    // FINAL MAZE DRAW
    drawmaze(maze);
    std::cout << "Maze Solved!\n";
    std::cout << "Total Steps: " << totalsteps << "\n";

    std::cout << "Retry? (Y/N) ";
    std::string retry;
    std::cin >> retry;

    while(retry.length() != 1 || (retry[0] != 'y' && retry[0] != 'Y' && retry[0] != 'n' && retry[0] != 'N'))
    {
        std::cout << "Type either Y or N depending on if you want to retry";
        std::cin >> retry;
    }

    if(retry[0] == 'y' || retry[0] == 'Y')
    {
        std::cout << "\033[2J\033[H";
        std::cin.ignore(10000, '\n');
        goto start;
    }


    // end function
    std::cout << "\033[2J\033[H";
    return 0;
}

// DEVLOG
// ADD USER INPUT FOR WHICH SEARCH AND ALSO POSSIBLY MAZE SIZE (must be odd # by odd #)
// after that idk maybe implement raylib? if theres still time

void drawmaze(std::vector<std::vector<cell>> maze)
{
    std::string fullmaze;
    for(int i = 0; i < maze.size(); i++)
    {
        for(int j = 0; j < maze[0].size(); j++)
        {
            if(maze[i][j].display == '$') // in case of a current path
            {
                fullmaze += "\033[42m$ \033[0m"; // colour tile darker green
            }
            else if(maze[i][j].display == '#') // in case of a wall
            {
                fullmaze += "\033[100m# \033[0m"; // colour tile grey
            }
            else if(maze[i][j].display == ' ' && maze[i][j].visited) // in case of an already visited tile that isnt current path
            {
                fullmaze += "\033[102m  \033[0m"; // colour tile lighter green
            }
            else
            {
                fullmaze.push_back(maze[i][j].display);
                fullmaze.push_back(' ');
                // otherwise no colour tile
            }
        }
        fullmaze += "\n"; // newline after every row
    }
    std::cout << fullmaze;
    // since all that was saved to a string, print that string finally
}

void carvemaze(std::vector<std::vector<cell>> &maze)
{
    std::random_device rand;
    std::mt19937 generate(rand());
    // initialize random number generator

    std::stack<cell> carveinfo;
    std::stack<cell> ogvals;
    carveinfo.push(maze[1][1]);

    std::vector<int> vertchangescheck{2, -2, 0, 0};
    std::vector<int> horzchangescheck{0, 0, -2, 2};
    // down up left right are what the changes represent
    // might want to double check those directions to be sure

    int vertindex;
    int horzindex;
    while(carveinfo.size() > 0)
    {
        std::vector<cell> pushbuffer; // vector of all cells around it
        std::vector<cell> ogvalvec; // vector of cells before the change
        for(int i = 0; i < 4; i++) // loops through all 4 directions that can be currently carved to
        {
            vertindex = carveinfo.top().col + vertchangescheck[i]; // saves new veritcal
            horzindex = carveinfo.top().row + horzchangescheck[i]; // saves new horizontal
            if(vertindex > 0 && vertindex < maze.size()-1 && horzindex > 0 && horzindex < maze[0].size()-1 && maze[vertindex][horzindex].iswall)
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

int solvemaze_dfs(std::vector<std::vector<cell>> &maze)
{
    int totalsteps = 0; // counts the total amount of moves made

    std::random_device rand;
    std::mt19937 generate(rand());
    // initalize random number generator in function

    std::stack<cell> currcell;
    currcell.push(maze[1][1]);
    // initialize first value in the stack

    while(currcell.top().display != 'E') // runs while the guy hasnt reached the end yet
    {
        drawmaze(maze); // draw the maze
        std::vector<int> ymovevec{-1, 1, 0, 0};
        std::vector<int> xmovevec{0, 0, -1, 1};
        // up down left right

        std::vector<cell> movevals; // buffer vector
        for(int i = 0; i < 4; i++) // iterate once for each direction
        {
            int vertindex = currcell.top().col + ymovevec[i]; // find y value of next tile to check
            int horzindex = currcell.top().row + xmovevec[i];// find x value of next tile to check
            if(vertindex > 0 && vertindex < maze[0].size() && horzindex > 0 && horzindex < maze[0].size()-1 && (maze[vertindex][horzindex].display == ' ' || maze[vertindex][horzindex].display == 'S' || maze[vertindex][horzindex].display == 'E') &&  !(maze[vertindex][horzindex].display == '#') && !maze[vertindex][horzindex].visited)
            { 
                // this one basically checks if the new tile is in bounds, isnt an edge, is a valid tile to go into (not a wall), and hasnt been visited yet
                movevals.push_back(maze[vertindex][horzindex]);
                // and adds the new value to the buffer
            }
        }
        if(movevals.empty()) // if theres nowhere to go
        {
            currcell.top().display = ' ';
            maze[currcell.top().col][currcell.top().row].display = ' ';
            currcell.pop();
            // just go back to the previous cell
        }
        else
        {
            std::uniform_int_distribution<int> search(0, movevals.size()-1); 
            // same as carve but for this (randomly generate which direction to go)
            int searchindex = search(generate); // and generate the number
            currcell.push(movevals[searchindex]);
            maze[currcell.top().col][currcell.top().row].display = '$';
            maze[currcell.top().col][currcell.top().row].visited = true;
            // change display of new tile that is now being searched
        }

        totalsteps++;
        std::cout << "Total Steps: " << totalsteps;
        // increment total steps after each loop iteration/step to count steps

        std::cout << "\n\n"; // newlines !!
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // wait 100ms (0.1 seconds) before updating maze again
        std::cout << "\033[H"; // and clear screen
    }
    return totalsteps;
}

int solvemaze_bfs(std::vector<std::vector<cell>> &maze)
{
    std::queue<cell> currcell; // queue for saving current cell
    maze[1][1].visited = true;
    currcell.push(maze[1][1]); // initialize first/starting value in the maze
    int totalsteps = 0; // step counter

    while(currcell.front().display != 'E' && !currcell.empty()) // while not at the end and queue isnt empty
    {
        int strandcount = currcell.size();
        std::vector<int> ymovevec {-1, 1, 0, 0};
        std::vector<int> xmovevec {0, 0, -1, 1};
        // vectors for up down left right

        drawmaze(maze); // draw maze

        for(int i = 0; i < 4; i++) // iterate 4 times, one for each direction
        {
            int vertindex = currcell.front().col + ymovevec[i]; // new vertical row of val on the top of the queue added with the direction vector for vertical
            int horzindex = currcell.front().row + xmovevec[i]; // new horz row of val on the top of the queue added with the direction vector for horz

            if(vertindex > 0 && vertindex < maze.size()-1 && horzindex > 0 && horzindex < maze[0].size()-1 && (maze[vertindex][horzindex].display == ' ' || maze[vertindex][horzindex].display == 'S' || maze[vertindex][horzindex].display == 'E') &&  !(maze[vertindex][horzindex].display == '#') && !maze[vertindex][horzindex].visited)
            {
                // if new cell is in bounds, isnt a wall, and hasnt been visited yet
                maze[vertindex][horzindex].parent = &maze[currcell.front().col][currcell.front().row];
                maze[vertindex][horzindex].visited = true;
                currcell.push(maze[vertindex][horzindex]);
            }
        }
        {
            maze[currcell.front().col][currcell.front().row].display = '$';
            // change display of new tile that is now being searched
            currcell.pop(); // go to next value in the queue
        }

        totalsteps++;
        std::cout << "Total Steps: " << totalsteps << "\n";
        // increment and print number of steps taken
        std::cout << "Current Number of Strands: " << strandcount;
        // also print number of total strands at a time

        std::cout << "\n\n"; // newlines !!
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // wait 100ms (0.1 seconds) before updating maze again
        std::cout << "\033[H"; // and clear screen
    }

    maze[maze.size()-2][maze[0].size()-2].display = '$';
    maze[maze.size()-2][maze[0].size()-2].visited = true;
    return totalsteps;
}

void updatedisplayvals_bfs(std::vector<std::vector<cell>> &maze)
{
    cell* buffer = nullptr;
    std::stack<cell*> pathtostart;
    pathtostart.push(&maze[maze.size()-2][maze[0].size()-2]);

    for(int i = 0; i < maze.size(); i++) 
    {
        for(int j = 0; j < maze[0].size(); j++) 
        {
            if(maze[i][j].visited && maze[i][j].display == ' ') 
            {
                maze[i][j].display = '$';
            }
        }
    }

    while(true)
    {
    if(pathtostart.top()->parent == nullptr)
    {
        break;
    }
        buffer = pathtostart.top();
        pathtostart.push(buffer->parent);
    }

    size_t pathsize = pathtostart.size();

    for(size_t i = 0; i < pathsize; i++)
    {
        maze[pathtostart.top()->col][pathtostart.top()->row].display = ' ';
        maze[pathtostart.top()->col][pathtostart.top()->row].visited = true;
        pathtostart.pop();
        drawmaze(maze);
        std::cout << "Finding Shortest Path\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(25)); // wait 25ms (0.025 seconds) before updating maze again
        std::cout << "\033[H"; // and clear screen
    }

    std::cout << "\033[2J\033[H";

    for(int i = 0; i < maze.size(); i++)
    {
        for(int j = 0; j < maze[0].size(); j++)
        {
            if(maze[i][j].display == ' ' && maze[i][j].visited)
            {
                maze[i][j].display = '$';
            }
            else if(maze[i][j].display == '$' && maze[i][j].visited)
            {
                maze[i][j].display = ' ';
                maze[i][j].visited = true;
                drawmaze(maze);
                std::cout << "Inverting Symbols\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(25)); // wait 25ms (0.025 seconds) before updating maze again
                std::cout << "\033[H"; // and clear screen
            }
        }
    }
    std::cout << "\033[2J\033[H";
}