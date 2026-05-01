#include<bits/stdc++.h>
using namespace std;

//Open - Close Principle (  OCP)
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
    public:
    void printInvoice(ShoppingCart* cart){
        cout<<"Printing shopping cart Invoice:\n";
        for(auto& p:cart->getProducts()){
            cout<<"Name: "<<p->name<<" Price: "<< p->price<<endl;
        }
        cout<<"Total Price: "<<cart->calculateCartTotalPrice()<<endl;
    }
};

class DBPersistence{
    public: 
    virtual void save(ShoppingCart* cart) = 0;
};

class saveToSQLDB: public DBPersistence{
    public: 
    void save(ShoppingCart* cart) override {
        cout<<"Saving to sql database..."<<endl;
    }
};

class saveToMongoDB: public DBPersistence{
    public: 
    void save(ShoppingCart* cart) override {
        cout<<"Saving to mongo database...."<<endl;
    }
};

class saveToFile: public DBPersistence{
    public: 
    void save(ShoppingCart* cart) override {
        cout<<"Saving to file...."<<endl;
    }
};
int main(){

    ShoppingCart* cart = new ShoppingCart();
    cart->addProduct(new Product("Laptop", 150000));
    cart->addProduct(new Product("Chair", 8000));

    ShoppingCartInvoice* invoice= new ShoppingCartInvoice();
    invoice->printInvoice(cart);

    DBPersistence* sql= new saveToSQLDB();
    DBPersistence* mongo= new saveToMongoDB();
    DBPersistence* file= new saveToFile();

    sql->save(cart);
    mongo->save(cart);
    file->save(cart);
    return 0;
}
