# Elevator and optimizations

## How it works
* Takes as input the mode to solve the elevator problem and a file with the data for that problem.

* Validates that the specified files exist are readable and uses them to find the best solution.

* Supports the following modes:

	1. Recurse – Recursive calling of a function to find the best solution.

	2. Brute Force – Simple, tries every possible combination until it finds the best.

	3. Memoize – Recursion with saving the paths already checked and used if neeeded.

	4. Dynamic Programming – Takes a bottom->up approach, saves all the possible costs and all states.

* Ensures to find the "cheapest" cost (floors walked) when the elevator has a certain number of available stops.

* Prints the "cheapest" cost to the terminal and depending on the mode the entire lift plan or just the last stop.

* Fails safely with clear error messages if input is malformed or parameters are invalid.

## Best Method
For production use the best choice is dp because it take the least amount of time to execute and that is essential. Also, there could be multiple queries for something and dp stores its previously encountered states therefore it doesn't have to start from the beginning in the next queries depending on the circumstance.

## Example
```
$ ./elevate input1.txt --mode=dp --debug
40 40 40 40 40 40 40 40 40 40 40 40 40 40
40 35 30 27 24 20 16 12 12 12 12 12 14 16
40 35 30 26 22 18 14 10 10 8 6 4 4 4
Lift stops are: 7 11
The minimum cost is: 4
```

## Cloning
```sh
git clone https://github.com/metallaxis/elevator-problem.git
```

## Compiling
After cloning the repository run the following command:
```sh
make build (windows/linux)
```

## Running
Go to the build directory that was created from
```sh
make build (windows/linux)
```
and run:
```sh
./elevate
```
Then it will show the helper window with all the available subcommands

## Sources / Extra Info
[Recursion](https://en.wikipedia.org/wiki/Recursion_(computer_science))<br>
[Brute Force](https://en.wikipedia.org/wiki/Brute-force_search)<br>
[Memoizezation](en.wikipedia.org/wiki/Memoization)<br>
[Dynamic Programming](https://en.wikipedia.org/wiki/Dynamic_programming)<br>
[HW2 Webpage](https://progintro.github.io/assets/pdf/hw2.pdf)<br>
