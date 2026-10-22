// Reference solution for A05 (Orderbook). Spoilers.
//
// Key ideas:
//   1. Keep the backlog as two heaps: buys as a MAX-heap on price (best buy = highest),
//      sells as a MIN-heap on price (best sell = lowest). Each entry is (price, amount).
//   2. An incoming order eats the best opposite order while the prices cross
//      (buy: best sell <= buy price; sell: best buy >= sell price). Take min(amounts);
//      if the resting order is only partly used, push its remainder back.
//   3. Whatever is left of the incoming order rests in its own heap.
//   4. Amounts go up to 1e9 and add up, so use long long and take the modulo only at the end.
//
// Complexity: O(n log n) time (each order is pushed/popped O(1) amortised times), O(n) space.
#include <bits/stdc++.h>
using namespace std;

using Entry = pair<int, long long>;  // (price, amount)
using BuyBook = priority_queue<Entry>;                                 // highest price on top
using SellBook = priority_queue<Entry, vector<Entry>, greater<Entry>>;  // lowest price on top

// Trade `amount` with one resting order of `available`; returns how much traded.
long long tradeWith(long long& amount, long long available) {
    long long traded = min(available, amount);
    amount -= traded;
    return traded;
}

// Incoming BUY at `price`: eat the cheapest sells while they cost <= price.
// Returns the amount still unfilled.
long long buyFromSells(SellBook& sells, int price, long long amount) {
    while (amount > 0 && !sells.empty() && sells.top().first <= price) {
        auto [sellPrice, available] = sells.top();
        sells.pop();
        long long traded = tradeWith(amount, available);
        if (available > traded) {
            sells.push({sellPrice, available - traded});  // resting sell partly filled
        }
    }
    return amount;
}

// Incoming SELL at `price`: eat the highest buys while they pay >= price.
// Returns the amount still unfilled.
long long sellToBuys(BuyBook& buys, int price, long long amount) {
    while (amount > 0 && !buys.empty() && buys.top().first >= price) {
        auto [buyPrice, available] = buys.top();
        buys.pop();
        long long traded = tradeWith(amount, available);
        if (available > traded) {
            buys.push({buyPrice, available - traded});  // resting buy partly filled
        }
    }
    return amount;
}

// Sum of all amounts left in a book, modulo 1e9+7 (empties the book).
template <class Book>
long long totalAmount(Book& book) {
    const long long MOD = 1000000007;
    long long total = 0;
    while (!book.empty()) {
        total = (total + book.top().second) % MOD;
        book.pop();
    }
    return total;
}

int getNumberOfBacklogOrders(const vector<vector<int>>& orders) {
    BuyBook buys;
    SellBook sells;
    for (const auto& order : orders) {
        int price = order[0];
        long long amount = order[1];
        bool isBuy = order[2] == 0;
        if (isBuy) {
            long long left = buyFromSells(sells, price, amount);
            if (left > 0) buys.push({price, left});
        } else {
            long long left = sellToBuys(buys, price, amount);
            if (left > 0) sells.push({price, left});
        }
    }
    return (int)((totalAmount(buys) + totalAmount(sells)) % 1000000007);
}
