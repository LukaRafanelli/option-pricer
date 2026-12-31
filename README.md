# option-pricer
A Monte Carlo pricer for European call and put options, written in C++.

It simulates 1,000,000 possible one-year stock price paths, averages the option's payoff across them, and discounts the result back to today.

## Build and run

```
g++ -std=c++17 -O2 main.cpp -o pricer
.\pricer

```
## Results 
One-year European options:: spot $100, strike $100, 5% interest, 1% daily volatility (about 15.9% yearly).
| Option | Monte Carlo (1,000,000 paths) | Exact |
|---|---|---|
| Call | $8.914 ± 0.015 (95% margin) | $8.914 |
| Put | $4.037 | $4.037 |

## Notes
- Results are reproducible: the random number generator uses a fixed seed (42), so repeated runs of the same build give the same price.
- Assumes constant volatility and interest rate, and no dividends
- The exact call price comes from the Black-Scholes, and the exact put price comes from the put-call parity.
- Includes an implied volatility solver that uses bisection, tested by recovering the original volatility from a Black-Scholes price
- Uses antithetic variates, which cut the call's error margin by about a third compared with the same number of ordinary paths.