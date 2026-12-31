#include <iostream>
#include <random>
#include <algorithm> //std::max - takes the higher of the two values
#include <cmath> //std::exp - used for exponentiation
//chance that a standard normal value is below d
double normal_cdf(double d)
{
    return 0.5 * std::erfc(-d / std::sqrt(2.0));
}

double black_scholes_call(double S, double K, double r, double sigma, double T)

{
   double d1 = (std::log(S / K) + (r + sigma * sigma / 2.0) * T) / (sigma * std::sqrt(T));
   double d2 = d1 - sigma*(std::sqrt(T));
   return S * normal_cdf(d1) - K * std::exp(-r * T) * normal_cdf(d2);
}

//Volatility that makes Black-Scholes match an option price
double implied_vol(double market_price, double S, double K, double r, double T)
{
    double low = 0.001;
    double high = 3.0;

    for (int i = 0; i < 60; i++)
    {
        double mid = 0.5 * (low + high) ;
        double guess_price = black_scholes_call(S, K, r, mid, T);

        if (guess_price > market_price)
        {
            high = mid;

        }
        else
        {
            low = mid;
        }    
        
    }

    return (low + high) / 2.0;
}

int main()
{
    const int days = 252;
    const double r = 0.05;
    const double daily_vol = 0.01;
    const double spot = 100.0;  //today's stock price
    
    std::mt19937 rng(42); // seed for reproducibility
    std::normal_distribution<double> bell( r / days, daily_vol); 

    const int scenarios = 100'000;
    const double strike = 100.0;
    const double T = 1.0;

    double total_payoff = 0.0;
    double total_squared = 0.0;
    double total_put = 0.0;


    for (int s = 0; s < scenarios; s++)
{
    //start price at 100, (todays price)
    double price = spot;
    for (int i = 0; i < days; i++)
    {
        //move the price by one random day
        price = price * (1 + bell(rng));
    }
// add this scenario's payoff to toal_payoff
double payoff = std::max(price - strike, 0.0);
total_payoff += payoff;
total_squared += payoff * payoff;
double put_payoff = std:: max(strike - price, 0.0);
total_put += put_payoff;
}
// option price = discount * total payoff / scenarios
double option_price = std::exp(-r * T) * total_payoff / scenarios;
double put_price = std::exp(-r *T) *total_put / scenarios;
double mean = total_payoff / scenarios;
double mean_squared = total_squared / scenarios;
double std_error = std::exp(-r * T) * std::sqrt((mean_squared - mean * mean) / scenarios);
// print it
std::cout << "option price: " << option_price << std::endl;
std::cout << "95% margin: +/- " << 1.96 * std_error << "\n";
double sigma = daily_vol * std::sqrt(days);   // sigma = daily_vol * sqrt(days)
double exact = black_scholes_call(spot, strike, r, sigma, T);
std::cout << "Black-Scholes: " << exact << "\n";
std::cout << "Difference: " << option_price - exact << "\n";
std::cout << "Put price: " << put_price << "\n";
double exact_put = exact - spot + strike * std::exp(-r * T);
std::cout << "Exact put: " << exact_put << "\n";
double implied = implied_vol(exact, spot, strike, r, T);
std::cout << "Implied vol: " << implied << "\n";
return 0;


}





    
