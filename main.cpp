#include <iostream>
#include <random>
#include <algorithm> //std::max - takes the higher of the two values
#include <cmath>     //std::exp - used for exponentiation
// chance that a standard normal value is below d
double normal_cdf(double d)
{
    return 0.5 * std::erfc(-d / std::sqrt(2.0));
}

double black_scholes_call(double S, double K, double r, double sigma, double T)

{
    double d1 = (std::log(S / K) + (r + sigma * sigma / 2.0) * T) / (sigma * std::sqrt(T));
    double d2 = d1 - sigma * (std::sqrt(T));
    return S * normal_cdf(d1) - K * std::exp(-r * T) * normal_cdf(d2);
}

//How much the call price changes when the stock moves up or down by $1
double call_delta(double S, double K, double r, double sigma, double T)
{
    double d1 =  (std::log(S / K) + (r + sigma * sigma / 2.0) * T ) / (sigma * std::sqrt(T));
    return normal_cdf(d1);

}

// Volatility that makes Black-Scholes match an option price
double implied_vol(double market_price, double S, double K, double r, double T)
{
    double low = 0.001;
    double high = 3.0;

    for (int i = 0; i < 60; i++)
    {
        double mid = 0.5 * (low + high);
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
    const double spot = 100.0; // today's stock price

    std::mt19937 rng(42); // seed for reproducibility
    
    const double drift = r / days;
    std::normal_distribution<double> bell(0.0, daily_vol);
    

    const int scenarios = 1'000'000;
    const int pairs = scenarios / 2;
    const double strike = 100.0;
    const double T = 1.0;

    double total_payoff = 0.0;
    double total_squared = 0.0;
    double total_put = 0.0;

   for (int p = 0; p < pairs; p++)
   {
        double up = spot;
        double down = spot;

        for (int i = 0; i < days; i++)
        {
            double shock = bell(rng);
            up = up * (1 + drift + shock);
            down = down * (1 + drift - shock);
        }
        // add this scenario's payoff to toal_payoff
        double payoff = (std::max(up - strike, 0.0) + std::max(down - strike, 0.0)) / 2.0;
        total_payoff += payoff;
        total_squared += payoff * payoff;
        double put_payoff = (std::max(strike - up, 0.0) + std::max(strike - down,0.0)) / 2.0;
        total_put += put_payoff;
    }
    // option price = discount * total payoff / scenarios
    double option_price = std::exp(-r * T) * total_payoff / pairs;
    double put_price = std::exp(-r * T) * total_put / pairs;
    double mean = total_payoff / pairs;
    double mean_squared = total_squared / pairs;
    double std_error = std::exp(-r * T) * std::sqrt((mean_squared - mean * mean) / pairs);
    // print it
    std::cout << "option price: " << option_price << std::endl;
    std::cout << "95% margin: +/- " << 1.96 * std_error << "\n";
    double sigma = daily_vol * std::sqrt(days); // sigma = daily_vol * sqrt(days)
    double exact = black_scholes_call(spot, strike, r, sigma, T);
    std::cout << "Black-Scholes: " << exact << "\n";
    std::cout << "Difference: " << option_price - exact << "\n";
    std::cout << "Put price: " << put_price << "\n";
    double exact_put = exact - spot + strike * std::exp(-r * T);
    std::cout << "Exact put: " << exact_put << "\n";
    double implied = implied_vol(exact, spot, strike, r, T);
    std::cout << "Implied vol: " << implied << "\n";
    std::cout << "Delta: " << call_delta(spot, strike, r, sigma, T) << "\n"; 
    return 0;
}
