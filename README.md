# option-pricer
A Monte Carlo pricer for European call options, written in C++.

It simulates 100,000 possible one-year stock price paths, averages the option's payoff across them, and discounts the result back to today.

## Build and run

```
g++ -std=c++17 -O2 main.cpp -o pricer
.\pricer

```
## Results 
One-year European call:: spot $100, strike $100, 5% interest, 1% daily volatility (about 15.9% yearly).
| Method | Price |
| --- | --- |
| Monte Carlo (100,000 paths) | $8.905 ± 0.073 (95% margin) |
| Black-Scholes | $8.914 |

## Notes
- Results are reproducible: the random number generator uses a fixed seed (42), so repeated runs of the same build give the same price.
- Assumes constant volatility and interest rate, and no dividends