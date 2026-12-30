# option-pricer
A Monte Carlo pricer for European call options, written in C++.

It simulates 100,000 possible one-year stock price paths, averages the option's payoff across them, and discounts the result back to today.

## Build and run

```
g++ -std=c++17 -O2 main.cpp -o pricer
.\pricer

```

## Notes
- Results are reproducible: the random number generator uses a fixed seed (42), so repeated runs of the same build give the same price.
- Assumes constant volatility and interest rate, and no dividends