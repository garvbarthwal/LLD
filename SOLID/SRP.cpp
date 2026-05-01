#include<bits/stdc++.h>
using namespace std;

class Product{
    public:
    string name;
    double price;

    Product(string name, double price){
        this->name=name;
        this->price=price;
    }
};

class ShoppingCart{
    vector<Product*> products;
    public:
    void addProduct(Product* product){
        products.push_back(product);
    }
    vector<Product*> getProducts(){
        return products;
    }

    double calculateCartTotalPrice(){
        double price=0;
        // for(int i=0; i<products.size(); i++){
        //     price+=products[i]->price;
        // }

        for(auto& p:products){
            price+=p->price;
        }
        return price;
    }
};

class ShoppingCartInvoice{
    ShoppingCart* cart= new ShoppingCart();
    public:
    void printInvoice(ShoppingCart* cart){
        cout<<"Printing shopping cart Invoice:\n";
        for(auto& p:cart->getProducts()){
            cout<<"Name: "<<p->name<<" Price: "<< p->price<<endl;
        }
        cout<<"Total Price: "<<cart->calculateCartTotalPrice()<<endl;
    }
};

int main(){

    ShoppingCart* cart = new ShoppingCart();
    cart->addProduct(new Product("Laptop", 150000));
    cart->addProduct(new Product("Chair", 8000));

    ShoppingCartInvoice* invoice= new ShoppingCartInvoice();
    invoice->printInvoice(cart);
    return 0;
}
