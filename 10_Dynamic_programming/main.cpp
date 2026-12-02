#include <iostream>
#include <limits>
#include <span>
#include <format>
#include <vector>
#include <string>    // added by me (std::string)
#include <algorithm> // added by me (std::min)
#include <utility>   // added by me (std::move)


// Use a large value to represent an unreachable amount.
// Dividing by 2 leaves room for the additions performed by the algorithm.
constexpr int INF = std::numeric_limits<int>::max() / 2;

// Count recursive calls across the examples; this counter is not reset between them.
static int count = 1;


// Return the minimum number of coins needed to form x.
// Try every coin recursively, without storing previously computed results.
static int solveRecursiveNaive(int x,std::span<const int> coins, int tab = 0) {

    // Indentation shows recursion depth.
    // Repeated amounts are recalculated, increasing the computational work.
    std::cout << std::format("count: {:3d} {:5}|->solve({:d})",count++, std::string(tab * 2, ' '),x) << std::endl;

    // A negative remainder is invalid; zero requires no additional coins.
    if (x < 0) return INF;
    if (x == 0) return 0;

    int best = INF;

    // Choose one coin, solve the remaining amount, and keep the smallest result.
    for (const int c : coins) {
        int solve = solveRecursiveNaive(x - c, coins, tab + 1) + 1;
        best = std::min(best, solve);
    }

    return best;
}


// Demonstrate the recursive approach without memoization.
static void dynamic_programming_example_1() {

    std::cout << "\n========== Dynamic programming example 1: naive recursion ==========" << std::endl;

    const std::vector<int> coins = {1, 3, 4};
    constexpr int target = 15;

    std::cout << "Coin change problem {1, 3, 4} | target: "
              << target << std::endl;


    std::cout << "\n--- Exploring recursive calls ---" << std::endl;
    std::cout << "Each call tries to solve the remaining amount." << std::endl;
    std::cout << "Indentation represents recursion depth; repeated amounts are recalculated." << std::endl;

    int ansNaive = solveRecursiveNaive(target, coins);


    std::cout << "\n--- Naive recursion complete ---" << std::endl;

    std::cout << "Result: " << ansNaive << std::endl;
}


// Solve the remaining amount recursively and reuse results stored in memory.
// ready[x] records whether value[x] has already been computed.
static int solveMemoizedHelper(int x, std::span<const int> coins, std::vector<bool>& ready, std::vector<int>& value, int tab = 0)
{
    std::cout << std::format("count: {:3d} {:s}|-> solve({:d})", count++, std::string(tab*2,' '), x)<< std::endl;

    // Reject negative amounts before accessing the tables.
    if(x<0) return INF;


    // Return a stored result instead of exploring the same subproblem again.
    if(ready[x])
    {
        std::cout<<std::format("[Memoized] solve({:d}) = {:d}", x,value[x])<<std::endl;

        return value[x];
    }


    // No coins are needed to form an amount of zero.
    if(x == 0) return 0;

    int best = INF;


    // Try each coin and keep the minimum number of coins required.
    for(const int c : coins)
    {
        int solve = solveMemoizedHelper(x-c, coins, ready, value, tab +1) +1;
        best = std::min(best, solve);
    }


    // Store the completed result so later calls can reuse it.
    ready[x] = true;
    value[x] = best;

    std::cout<<std::format("[Stored] solve({:d}) = {:d}", x, value[x])<<std::endl;

    return best;
}


// Demonstrate top-down dynamic programming with memoization.
static void dynamic_programming_example_2()
{
    std::cout << "\n========== Dynamic programming example 2: memoized recursion ==========" << std::endl;

    const std::vector<int> coins {1, 3, 4};
    int target = 15;


    // Create one position for every amount from 0 through target.
    std::cout << "\n--- Preparing the memoization tables ---" << std::endl;

    std::vector<bool> ready(target + 1, false);
    std::vector<int> value(target +1, INF);

    std::cout << "Coins: {1, 3, 4} | Target: " << target << std::endl;
    std::cout << "ready[x]: whether the result has been computed." << std::endl;
    std::cout << "value[x]: the stored minimum number of coins." << std::endl;


    std::cout << "\n--- Exploring calls and reusing stored results ---" << std::endl;
    std::cout << "The call counter continues from the previous example." << std::endl;

    int ansMemoized = solveMemoizedHelper(target, coins, ready, value);


    std::cout << "\n--- Memoized recursion complete ---" << std::endl;

    std::cout<<std::format("Result: solve({:d}) = {:d}", target, ansMemoized) << std::endl;
}


// Exam reminder: compare the naive recursion's exponential growth
// with the O(k * n) dynamic programming approach, where k is the number of coin types.


// Store both the minimum counts and the choices needed to reconstruct a solution.
struct DPResult {
    std::vector<int> table; // Minimum number of coins required for each amount.
    std::vector<int> choice; // First coin selected for an optimal solution to each amount.
};


// Build solutions from amount 0 up to n using previously computed smaller amounts.
static DPResult solveIterativeOptimal (int n, std::span<const int> coins)
{
    std::cout << "\n--- Preparing the bottom-up tables ---" << std::endl;

    std::vector<int> value(n+1, INF);
    std::vector<int> first(n+1, -1);

    // Base case: forming zero requires zero coins.
    value[0] = 0;

    std::cout << "value[0] = 0" << std::endl;
    std::cout << "Other counts start at INF; recorded coin choices start at -1." << std::endl;


    std::cout << "\n--- Solving amounts in increasing order ---" << std::endl;

    for(int x = 1; x<= n; ++x)
    {
        std::cout<<std::format("x = {:2d} : ", x);

        // Consider a coin only when it does not exceed the current amount.
        // Update the count and choice only when this candidate improves the result.
        for(const int c:coins)
        {
            if((x-c >= 0) && value[x-c] + 1 < value[x])
            {
                value[x] = value[x - c] + 1;
                first[x] = c;
            }
        }

        std::cout<<std::format("Minimum number of coins: {:d} | First recorded coin: {:d}", value[x], first[x])<<std::endl;
    }


    std::cout << "\n--- Bottom-up tables complete ---" << std::endl;

    return  {std::move(value), std::move(first)};
}


// Print the amounts as column headings and their corresponding table values below.
static void printDPResult(const std::string& title, const std::vector<int>& vec)
{
    std::cout << "\n----------------------------------------" << std::endl;

    std::cout<< title << std::endl;
    std::cout<< "x: ";

    for(size_t x = 0; x < vec.size(); ++x)
    {
        std::cout<<std::format("{:4d}", x);
    }

    std::cout<<std::endl <<"v: ";

    for(const int v: vec)
    {
        std::cout<<std::format("{:4d}", v);
    }

    std::cout<<std::endl;

    std::cout << "----------------------------------------" << std::endl;
}


// Demonstrate bottom-up dynamic programming and display both result tables.
static void dynamic_programming_example_3()
{
    std::cout << "\n========== Dynamic programming example 3: bottom-up tables ==========" << std::endl;

    const std::vector<int> coins = {1, 3, 4};
    int target = 15;

    std::cout << "\nCoins: {1, 3, 4} | Target: " << target << std::endl;

    DPResult optimal = solveIterativeOptimal(target, coins);


    std::cout << "\n--- Reading the completed tables ---" << std::endl;
    std::cout << "x identifies the amount; v contains the corresponding table entry." << std::endl;

    printDPResult("Table value[x] (minimum number of coins)", optimal.table);

    printDPResult("Table first[x] (recorded coin)", optimal.choice);
}


// Follow the recorded choices to print one optimal combination of coins.
static void printOptimalCoins(int n, const DPResult& result)
{
    std::cout << "\n--- Checking whether the target is reachable ---" << std::endl;

    if(result.table[n] >= INF)
    {
        std::cout<<"No solution exists for x: "<< n <<std::endl;

        return;
    }


    std::cout << "\n--- Reconstructing one optimal coin combination ---" << std::endl;
    std::cout << "Take the recorded coin, subtract it, and continue with the remaining amount." << std::endl;

    std::cout<< std::format("Optimal reconstruction for x = {:d} ({:d} coins)", n, result.table[n])<<std::endl;

    int curr = n; // Current remaining amount.


    while(curr > 0){
        int coinUsed = result.choice[curr];

        std::cout << std::format("{:d} {:s} ", coinUsed, ((curr - coinUsed)>0) ? "+" : "");

        curr -= coinUsed;   // Continue with the remaining subproblem.
    }

    std::cout<< std::format("= {:d}", n)<<std::endl;
}


// Compute the tables and reconstruct an optimal solution for the target.
static void dynamic_programming_example_4()
{
    std::cout << "\n========== Dynamic programming example 4: optimal reconstruction ==========" << std::endl;

    const std::vector<int> coins = {1, 3, 4};
    constexpr int target = 15;

    std::cout << "\nCoins: {1, 3, 4} | Target: " << target << std::endl;

    DPResult optimal = solveIterativeOptimal(target, coins);

    printOptimalCoins(target, optimal);
}


int main() {
    std::cout << "Dynamic programming!" << std::endl;

    dynamic_programming_example_1();

    dynamic_programming_example_2();

    dynamic_programming_example_3();

    dynamic_programming_example_4();

    return 0;
}