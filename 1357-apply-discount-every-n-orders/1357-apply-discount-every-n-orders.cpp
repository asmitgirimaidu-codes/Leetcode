class Cashier {
private:
    int n;
    int discount;
    int customerCount;
    int priceArr[201];

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->customerCount = 0;
        memset(priceArr, 0, sizeof(priceArr));

        for (size_t i = 0; i < products.size(); ++i) {
            priceArr[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;
        double bill = 0.0;

        for (size_t j = 0; j < product.size(); ++j) {
            bill += static_cast<double>(amount[j]) * priceArr[product[j]];
        }

        if (customerCount % n == 0) {
            bill = bill * ((100.0 - discount) / 100.0);
        }

        return bill;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */