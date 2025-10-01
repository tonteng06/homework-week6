

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <iomanip>
#include <algorithm>

// ---------- Abstract interface (Discountable) ----------
class Discountable {
public:
    virtual ~Discountable() = default;
    // Apply a percentage discount (0-100)
    virtual void applyDiscount(double percent) = 0;
    virtual double getPrice() const = 0;
    virtual std::string getName() const = 0;
};

// ---------- Base Product class ----------
class Product : public Discountable {
protected:
    std::string id;
    std::string name;
    double price;
public:
    Product() : id(""), name("Unnamed"), price(0.0) {}
    Product(const std::string& id, const std::string& name, double price)
        : id(id), name(name), price(price) {}
    virtual ~Product() {}

    // Accessors
    std::string getId() const { return id; }
    virtual std::string getName() const override { return name; }
    virtual double getPrice() const override { return price; }

    // Mutators
    void setPrice(double p) { price = p; }

    // Discountable implementation (default behavior)
    virtual void applyDiscount(double percent) override {
        if (percent < 0) percent = 0;
        if (percent > 100) percent = 100;
        price = price * (1.0 - percent / 100.0);
    }

    virtual void print() const {
        std::cout << "Product[" << id << "] " << name << " - $" << std::fixed << std::setprecision(2) << price;
    }
};

// ---------- Derived classes ----------
class Electronics : public Product {
    int warrantyMonths;
public:
    Electronics(const std::string& id, const std::string& name, double price, int warrantyMonths = 12)
        : Product(id, name, price), warrantyMonths(warrantyMonths) {}
    virtual ~Electronics() {}

    int getWarranty() const { return warrantyMonths; }

    void print() const override {
        std::cout << "Electronics[" << id << "] " << name << " (warranty: " << warrantyMonths << " months) - $"
                  << std::fixed << std::setprecision(2) << price;
    }
};

class Clothing : public Product {
    std::string size;
    std::string color;
public:
    Clothing(const std::string& id, const std::string& name, double price, const std::string& size = "M", const std::string& color = "Black")
        : Product(id, name, price), size(size), color(color) {}
    virtual ~Clothing() {}

    void print() const override {
        std::cout << "Clothing[" << id << "] " << name << " (size: " << size << ", color: " << color << ") - $"
                  << std::fixed << std::setprecision(2) << price;
    }
};

// Another derived product example
class Book : public Product {
    std::string author;
public:
    Book(const std::string& id, const std::string& name, double price, const std::string& author = "Unknown")
        : Product(id, name, price), author(author) {}
    virtual ~Book() {}
    void print() const override {
        std::cout << "Book[" << id << "] \"" << name << "\" by " << author << " - $"
                  << std::fixed << std::setprecision(2) << price;
    }
};

// ---------- Template Inventory class ----------
template<typename T>
class Inventory {
    std::vector<std::shared_ptr<T>> items;
public:
    Inventory() = default;
    void add(const std::shared_ptr<T>& item) { items.push_back(item); }
    void removeById(const std::string& id) {
        items.erase(std::remove_if(items.begin(), items.end(),
            [&](const std::shared_ptr<T>& p){ return p->getId() == id; }), items.end());
    }
    std::shared_ptr<T> findById(const std::string& id) const {
        for (auto &it : items) if (it->getId() == id) return it;
        return nullptr;
    }
    void listAll() const {
        std::cout << "Inventory contains " << items.size() << " item(s):\n";
        for (const auto &it : items) {
            it->print();
            std::cout << "\n";
        }
    }
    size_t size() const { return items.size(); }
};

// ---------- ShoppingCart class with operator overloading ----------
class ShoppingCart {
    std::vector<std::shared_ptr<Product>> products;
public:
    ShoppingCart() = default;
    // add product (operator+)
    ShoppingCart& operator+(const std::shared_ptr<Product>& p) {
        products.push_back(p);
        return *this;
    }
    // remove product by id (operator-)
    ShoppingCart& operator-(const std::string& productId) {
        products.erase(std::remove_if(products.begin(), products.end(),
            [&](const std::shared_ptr<Product>& p){ return p->getId() == productId; }), products.end());
        return *this;
    }
    double total() const {
        double sum = 0.0;
        for (const auto &p : products) sum += p->getPrice();
        return sum;
    }
    void listItems() const {
        std::cout << "Shopping cart (" << products.size() << " item(s)):\n";
        for (const auto &p : products) {
            p->print();
            std::cout << "\n";
        }
        std::cout << "Total: $" << std::fixed << std::setprecision(2) << total() << "\n";
    }
    const std::vector<std::shared_ptr<Product>>& getProducts() const { return products; }
    void clear() { products.clear(); }
};

// ---------- Order class ----------
class Order {
    static int nextOrderId;
    int orderId;
    std::vector<std::shared_ptr<Product>> items;
    double amountPaid;
public:
    Order() : orderId(++nextOrderId), amountPaid(0.0) {}
    Order(const ShoppingCart& cart) : orderId(++nextOrderId), amountPaid(0.0) {
        items = cart.getProducts();
    }
    void setPaid(double amount) { amountPaid = amount; }
    double total() const {
        double sum = 0.0;
        for (const auto &p : items) sum += p->getPrice();
        return sum;
    }
    void printReceipt() const {
        std::cout << "Order #" << orderId << " receipt:\n";
        for (const auto &p : items) {
            p->print();
            std::cout << "\n";
        }
        std::cout << "Total: $" << std::fixed << std::setprecision(2) << total() << "\n";
        std::cout << "Amount paid: $" << std::fixed << std::setprecision(2) << amountPaid << "\n";
    }
};

int Order::nextOrderId = 0;

// ---------- Utility: apply a site-wide promo to a Discountable pointer ----------
void applySiteWidePromotion(Discountable& d, double percent) {
    d.applyDiscount(percent);
}

// ---------- Example usage in main ----------
int main() {
    std::cout << "=== E-commerce Product Management System Demo ===\n\n";

    // Create inventory (templated)
    Inventory<Product> inventory;

    // Create some products (stored as shared_ptr<Product> to support polymorphism)
    auto e1 = std::make_shared<Electronics>("E1001", "Smartphone X", 799.99, 24);
    auto e2 = std::make_shared<Electronics>("E1002", "Wireless Headphones", 199.50, 12);
    auto c1 = std::make_shared<Clothing>("C2001", "T-Shirt", 19.99, "L", "White");
    auto b1 = std::make_shared<Book>("B3001", "C++ Programming", 49.95, "Bjarne Stroustrup");

    // Add to inventory
    inventory.add(e1);
    inventory.add(e2);
    inventory.add(c1);
    inventory.add(b1);

    inventory.listAll();
    std::cout << "\n";

    // Create a shopping cart and use operator overloading to add products
    ShoppingCart cart;
    cart + e1; // add smartphone
    cart + c1; // add t-shirt
    cart + b1; // add book
    std::cout << "Initial cart:\n";
    cart.listItems();
    std::cout << "\n";

    // Apply site-wide promotion (10%) to one item (demonstrates abstract interface usage)
    std::cout << "Applying 10% site-wide promotion to Wireless Headphones (E1002)...\n";
    if (auto ptr = inventory.findById("E1002")) {
        applySiteWidePromotion(*ptr, 10.0);
    }
    inventory.listAll();
    std::cout << "\n";

    // Demonstrate removing an item via operator-
    std::cout << "Removing T-Shirt (C2001) from cart using operator-...\n";
    cart - std::string("C2001");
    cart.listItems();
    std::cout << "\n";

    // Create an order from the cart
    Order order(cart);
    order.setPaid(order.total());
    order.printReceipt();

    std::cout << "\nDemo finished.\n";
    return 0;
}
