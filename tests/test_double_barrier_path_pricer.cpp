#include <ql/experimental/barrieroption/mcdoublebarrierengine.hpp>

#include <cmath>
#include <functional>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace QuantLib;

int testsRun = 0;
int testsFailed = 0;

void checkClose(Real actual, Real expected, const std::string& name) {
    ++testsRun;
    if (std::fabs(actual - expected) > 1.0e-12) {
        ++testsFailed;
        std::cerr << "FAIL: " << name << " expected " << expected
                  << ", got " << actual << '\n';
    } else {
        std::cout << "PASS: " << name
                  << " | expected=" << std::setprecision(17) << expected
                  << " actual=" << actual << '\n';
    }
}

void checkThrows(const std::function<void()>& action,
                 const std::string& expectedMessage,
                 const std::string& name) {
    ++testsRun;
    try {
        action();
        ++testsFailed;
        std::cerr << "FAIL: " << name << " did not throw\n";
    } catch (const std::runtime_error& error) {
        if (std::string(error.what()).find(expectedMessage) == std::string::npos) {
            ++testsFailed;
            std::cerr << "FAIL: " << name << " threw: " << error.what() << '\n';
        } else {
            std::cout << "PASS: " << name
                      << " | expected exception containing: "
                      << expectedMessage << '\n';
        }
    }
}

DoubleBarrierPathPricer makePricer(
    DoubleBarrier::Type barrierType,
    Option::Type optionType = Option::Call,
    Real strike = 100.0,
    Real rebate = 7.0) {
    std::vector<DiscountFactor> discounts{1.0, 0.99, 0.97, 0.94};
    auto process = std::make_shared<StochasticProcess1D>();
    PseudoRandom::ursg_type sequence(3, PseudoRandom::urng_type(5));
    return DoubleBarrierPathPricer(barrierType, 80.0, 120.0, rebate,
                                   optionType, strike, discounts,
                                   process, sequence);
}

Path path(std::initializer_list<Real> values) {
    std::vector<Real> prices(values);
    std::vector<Time> times(prices.size());
    for (Size i = 0; i < times.size(); ++i)
        times[i] = static_cast<Time>(i);
    return Path(times, prices);
}

void testKnockOutBehavior() {
    checkClose(makePricer(DoubleBarrier::KnockOut)(path({100, 105, 110, 115})),
               15.0 * 0.94, "knock-out call pays terminal payoff without hit");
    checkClose(makePricer(DoubleBarrier::KnockOut, Option::Put, 110.0)(
                   path({100, 103, 101, 90})),
               20.0 * 0.94, "knock-out put pays terminal payoff without hit");
    checkClose(makePricer(DoubleBarrier::KnockOut)(path({100, 121, 130, 140})),
               7.0 * 0.99, "knock-out high hit pays rebate at first hit");
    checkClose(makePricer(DoubleBarrier::KnockOut)(path({100, 95, 79, 125})),
               7.0 * 0.97, "knock-out low hit pays rebate at first hit");
    checkClose(makePricer(DoubleBarrier::KnockOut)(path({100, 120, 110, 115})),
               7.0 * 0.99, "upper barrier equality counts as a hit");
    checkClose(makePricer(DoubleBarrier::KnockOut)(path({100, 80, 90, 115})),
               7.0 * 0.99, "lower barrier equality counts as a hit");
    checkClose(makePricer(DoubleBarrier::KnockOut)(path({100, 105, 110, 121})),
               7.0 * 0.94, "knock-out crossing on last step uses last discount");
}

void testKnockInBehavior() {
    checkClose(makePricer(DoubleBarrier::KnockIn)(path({100, 105, 110, 115})),
               7.0 * 0.94, "knock-in without hit pays terminal rebate");
    checkClose(makePricer(DoubleBarrier::KnockIn)(path({100, 121, 90, 140})),
               40.0 * 0.94, "knock-in hit pays terminal call payoff");
    checkClose(makePricer(DoubleBarrier::KnockIn, Option::Put, 150.0)(
                   path({100, 79, 130, 90})),
               60.0 * 0.94, "knock-in put uses terminal value after early hit");
    checkClose(makePricer(DoubleBarrier::KnockIn, Option::Put, 150.0)(
                   path({100, 105, 110, 79})),
               71.0 * 0.94, "knock-in crossing on last step pays terminal put");
}

Real fixedSeedMonteCarlo(DoubleBarrier::Type barrierType,
                         Option::Type optionType,
                         Real strike) {
    const Size samples = 4096;
    std::minstd_rand generator(58203);
    DoubleBarrierPathPricer pricer = makePricer(barrierType, optionType, strike);
    Real sum = 0.0;

    for (Size sample = 0; sample < samples; ++sample) {
        std::vector<Real> prices{100.0};
        for (Size step = 0; step < 3; ++step) {
            const long centered = static_cast<long>(generator() % 5001) - 2500;
            prices.push_back(prices.back() *
                             (1.0 + static_cast<Real>(centered) / 10000.0));
        }

        std::vector<Time> times{0.0, 1.0, 2.0, 3.0};
        sum += pricer(Path(times, prices));
    }

    return sum / static_cast<Real>(samples);
}

void testFixedSeedMonteCarlo() {
    const Real knockOutCall = fixedSeedMonteCarlo(
        DoubleBarrier::KnockOut, Option::Call, 100.0);
    const Real knockInPut = fixedSeedMonteCarlo(
        DoubleBarrier::KnockIn, Option::Put, 100.0);

    std::cout << "FIXED_SEED_MC knock-out-call=" << std::setprecision(17)
              << knockOutCall << '\n';
    std::cout << "FIXED_SEED_MC knock-in-put=" << std::setprecision(17)
              << knockInPut << '\n';

    checkClose(knockOutCall, 5.5867774908204222,
               "fixed-seed Monte Carlo knock-out call price");
    checkClose(knockInPut, 10.277487283443939,
               "fixed-seed Monte Carlo knock-in put price");
}

void testValidation() {
    auto construct = [](Real low, Real high, Real strike) {
        std::vector<DiscountFactor> discounts{1.0, 0.99};
        auto process = std::make_shared<StochasticProcess1D>();
        PseudoRandom::ursg_type sequence(1, PseudoRandom::urng_type(5));
        return DoubleBarrierPathPricer(DoubleBarrier::KnockOut, low, high, 1.0,
                                       Option::Call, strike, discounts,
                                       process, sequence);
    };

    checkThrows([&] { construct(80.0, 120.0, -1.0); },
                "strike less than zero", "negative strike rejected");
    checkThrows([&] { construct(0.0, 120.0, 100.0); },
                "low barrier", "nonpositive low barrier rejected");
    checkThrows([&] { construct(80.0, 0.0, 100.0); },
                "high barrier", "nonpositive high barrier rejected");
    checkThrows([&] { makePricer(DoubleBarrier::KnockOut)(path({100})); },
                "path cannot be empty", "one-node path rejected");
    checkThrows([&] { makePricer(DoubleBarrier::KnockOut)(path({})); },
                "path cannot be empty", "empty path rejected");
    checkThrows(
        [&] {
            makePricer(static_cast<DoubleBarrier::Type>(99))(
                path({100, 105, 110, 115}));
        },
        "unknown barrier type", "unknown barrier type rejected");
}

}

int main() {
    testKnockOutBehavior();
    testKnockInBehavior();
    testFixedSeedMonteCarlo();
    testValidation();

    if (testsFailed == 0) {
        std::cout << "PASS: " << testsRun
                  << " DoubleBarrierPathPricer characterization checks\n";
        return 0;
    }

    std::cerr << "FAIL: " << testsFailed << " of " << testsRun
              << " checks failed\n";
    return 1;
}

