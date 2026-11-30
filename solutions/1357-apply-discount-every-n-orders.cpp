// ===== 做法一：從頭找價格 =====
class Cashier {
    int n, discount;                                 // 每幾位打折、折扣
    int cnt = 0;                                     // 來過幾位客人
    vector<int> products, prices;
    int findPrice(int id) {                          // 從頭一格一格找
        for (int i = 0; i < products.size(); i++)
            if (products[i] == id) return prices[i];
        return 0;
    }
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices)
        : n(n), discount(discount), products(products), prices(prices) {}
    double getBill(vector<int> product, vector<int> amount) {
        cnt++;                                       // 第幾位客人
        double total = 0;
        for (int j = 0; j < product.size(); j++)
            total += amount[j] * findPrice(product[j]);   // 每買一樣都要重新找一遍
        if (cnt % n == 0)                            // 輪到打折
            total = total * (100 - discount) / 100;
        return total;
    }
};

// ===== 做法二：雜湊表 =====
class Cashier {
public:
    int n, discount;                                 // 每幾位打折、折扣
    int cnt = 0;                                     // 來過幾位客人
    unordered_map<int, int> price;                   // 商品編號 → 價格
    Cashier(int n, int discount, vector<int>& products,
            vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        for (int i = 0; i < products.size(); i++)
            price[products[i]] = prices[i];          // 放進字典
    }
    double getBill(vector<int> product, vector<int> amount) {
        cnt++;                                       // 第幾位客人
        double total = 0;
        for (int j = 0; j < product.size(); j++)
            total += amount[j] * price[product[j]];  // 數量 × 單價
        if (cnt % n == 0)                            // 輪到打折
            total = total * (100 - discount) / 100;  // 先乘再除
        return total;
    }
};
