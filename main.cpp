#include <iostream>
#include <random>
#include <algorithm> //std::max - takes the higher of the two values
#include <cmath> //std::exp - used for exponentiation

int main()
{
    const int days = 252;
    const double r = 0.05;
    const double daily_vol = 0.01;
    
    std::mt19937 rng(42); // seed for reproducibility
    std::normal_distribution<double> bell( r / days, daily_vol); 

    const int scenarios = 100'000;
    const double strike = 100.0;
    const double T = 1.0;

    double total_payoff = 0.0;

    for (int s = 0; s < scenarios; s++)
{
    //start price at 100, (todays price)
    double price = 100.0;
    for (int i = 0; i < days; i++)
    {
        //move the price by one random day
        price = price * (1 + bell(rng));
    }
// add this scenario's payoff to toal_payoff
total_payoff += std::max(price - strike, 0.0);
}
// option price = discount * total payoff / scenarios
double option_price = exp(-r * T) * total_payoff / scenarios;
// print it
std::cout << "option price: " << option_price << std::endl;
return 0;
}





    
