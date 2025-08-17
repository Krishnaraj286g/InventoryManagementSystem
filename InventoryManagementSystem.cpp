#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;
struct  cartItem{
    string Name;
    int Qty;
    float Amount;
};

class Product{
    private:
        int PId,Q;
        string Name;
        float Price;
        vector<cartItem>Bill;



    public:
        Product(){}
        Product(int productId,string name,float price,int quantity){
            PId = productId;
            Q = quantity;
            Name = name;
            Price = price;
        }

        void AddProduct(int pId,string pname,float price,int q){
            ofstream out("products.txt",ios::app);
            if(!out){
                cerr<<"\nError opening file for writing!\n";
                return;
            }
            out<<pId<<","<<pname<<","<<price<<","<<q<<endl;
            out.close();
            cout<<"\nProduct added successfully!\n";

        }

        void ViewAllProducts(){
            vector<Product>Details;
            ifstream in("products.txt");
            if(!in){
                cerr<<"\nError opening file Reading!\n";
                return;
            }
            string pname;
            int pId,q;
            float price;

            while (in >> pId)
            {   
                char comma;
                in >> comma;
                getline(in,pname,',');
                in >> price;
                in >> comma;
                in >> q;

                Details.push_back(Product(pId,pname,price,q));
            }
            // cout << "\nProduct ID"<<"\t"<<"Product Name"<<"\t"<<"Product Price"<<"\t"<<"Product Quantity\n-------------------------------------------------------------------\n";
            cout << left << setw(12) << "Product ID"
            << setw(18) << "Product Name"
            << setw(15) << "Product Price"
            << setw(18) << "Product Quantity" << endl;
            cout << string(60,'-') << endl;


            for(auto &pro : Details){
                // cout<<pro.PId<<"\t"<<pro.Name<<"\t"<<pro.Price<<"\t"<<pro.Q<<endl;
                cout << left << setw(12) << pro.PId
                << setw(18) << pro.Name
                << setw(15) << pro.Price
                << setw(18) << pro.Q << endl;
            }
            in.close();
            cout << string(60,'-') << endl;

        }

        void SearchProductID(int SearchId){
            vector<Product>Details;
            ifstream in("products.txt");
            if(!in){
                cerr<<"\nError opening file Reading!\n";
                return;
            }
            string pname;
            int pId,q;
            float price;

            while (in >> pId)
            {   
                char comma;
                in >> comma;
                getline(in,pname,',');
                in >> price;
                in >> comma;
                in >> q;

                Details.push_back(Product(pId,pname,price,q));
            }
            // cout << "\nProduct ID"<<"\t"<<"Product Name"<<"\t"<<"Product Price"<<"\t"<<"Product Quantity\n-------------------------------------------------------------------\n";
            bool valid = false;
            for(auto &pro : Details){
                if(pro.PId == SearchId){
                    valid = true;
                }
            }

            string Result = (valid) ? "\n-------------------------- Product Found! -------------------------------\n":"\n-------------------------- Product Not Found! -------------------------------\n";
            cout<<Result;
            for(auto &pro : Details){
                if(pro.PId == SearchId){
                    cout<<"\nProduct ID: "<<pro.PId<<"\nProduct Name: "<<pro.Name<<"\nProduct Price: "<<pro.Price<<"\nProduct Quantity: "<<pro.Q<<endl;
                }
            }
            in.close();

            if(valid){
                cout<<"\n----------------------------------------------------------------------------\n";
            }
        }

        void SearchProductName(string SearchName){
            vector<Product>Details;
            ifstream in("products.txt");
            if(!in){
                cerr<<"\nError opening file Reading!\n";
                return;
            }
            string pname;
            int pId,q;
            float price;

            while (in >> pId)
            {   
                char comma;
                in >> comma;
                getline(in,pname,',');
                in >> price;
                in >> comma;
                in >> q;

                Details.push_back(Product(pId,pname,price,q));
            }
            // cout << "\nProduct ID"<<"\t"<<"Product Name"<<"\t"<<"Product Price"<<"\t"<<"Product Quantity\n-------------------------------------------------------------------\n";
            bool valid = false;
            for(auto &pro : Details){
                if(pro.Name == SearchName){
                    valid = true;
                }
            }

            string Result = (valid) ? "\n-------------------------- Product Found! -------------------------------\n":"\n-------------------------- Product Not Found! -------------------------------\n";
            cout<<Result;
            for(auto &pro : Details){
                if(pro.Name == SearchName){
                    cout<<"\nProduct ID: "<<pro.PId<<"\nProduct Name: "<<pro.Name<<"\nProduct Price: "<<pro.Price<<"\nProduct Quantity: "<<pro.Q<<endl;
                }
            }
            in.close();
            if(valid){
                cout<<"\n---------------------------------------------------------------------------------\n";
            }
        }

        void UpdateProducts(int SearchId,int Uq){
            vector<Product>Details;
            ifstream in("products.txt");
            if(!in){
                cerr<<"\nError opening file Reading!\n";
                return;
            }
            string pname;
            int pId,q;
            float price;

            while (in >> pId)
            {   
                char comma;
                in >> comma;
                getline(in,pname,',');
                in >> price;
                in >> comma;
                in >> q;

                Details.push_back(Product(pId,pname,price,q));
            }
            // cout << "\nProduct ID"<<"\t"<<"Product Name"<<"\t"<<"Product Price"<<"\t"<<"Product Quantity\n-------------------------------------------------------------------\n";
            bool valid = false;
            for(auto &pro : Details){
                if(pro.PId == SearchId){
                    valid = true;
                }
            }

            string Result = (valid) ? "\n-------------------------- Product Found! -------------------------------\n":"\n-------------------------- Product Not Found! -------------------------------\n";
            cout<<Result;
            for(auto &pro : Details){
                if(pro.PId == SearchId){
                    pro.Q+=Uq;
                    cout<<"\nStock updated! New Quantity: "<<pro.Q;
                }
            }

            ofstream out("products.txt",ios::trunc);
            for (auto &pro : Details)
            {
                out<<pro.PId<<","<<pro.Name<<","<<pro.Price<<","<<pro.Q<<endl;  
            }
            out.close();
            in.close();

            if(valid){
                cout<<"\n----------------------------------------------------------------------------\n";
            }
        }

        void ReduceStock(int ProId,int ProQ){
            vector<Product>Details;
            ifstream in("products.txt");
            if(!in){
                cerr<<"\nError opening file Reading!\n";
                return;
            }
            string pname;
            int pId,q;
            float price;

            while (in >> pId)
            {   
                char comma;
                in >> comma;
                getline(in,pname,',');
                in >> price;
                in >> comma;
                in >> q;

                Details.push_back(Product(pId,pname,price,q));
            }
            bool found = false;
            for(auto &pro : Details){
                if(pro.PId == ProId){
                    if(pro.Q >= ProQ){
                        float amount = pro.Price*ProQ;
                        pro.Q -= ProQ;
                        Bill.push_back({pro.Name,ProQ,amount});
                    }
                    else{
                        cout<<"Not enough stock for: "<<pro.Name<<endl;
                    }
                    found = true;
                }
            }

            if(!found){
                cout<<"Invalid Product ID!\n";
            }

            ofstream out("products.txt",ios::trunc);
            for (auto &pro : Details)
            {
                out<<pro.PId<<","<<pro.Name<<","<<pro.Price<<","<<pro.Q<<endl;  
            }
            out.close();
            in.close();
            

        }

        void GenerateBill(){
            float Total = 0;
            cout<<"\n==============================Customer Bill====================================\n"; 
            for(auto &item : Bill){
                cout<<item.Name<<"\tx"<<item.Qty<<"\t="<<item.Amount<<endl;
                Total += item.Amount;
            }
            cout<<"------------------------------------------------------------------------------\nTotal Bill: Rs. "<<Total<<"\n------------------------------------------------------------------------------\n";
        }


};

class Supplier {
    private:
        int SuppId;
        string SuppName, SuppContact;
    public:
        Supplier(){};
        Supplier(int userSuppId, string userSuppName, string userSuppContact){
            SuppId = userSuppId;
            SuppName = userSuppName;
            SuppContact = userSuppContact;
        }

        void AddSupplier(int SId,string SN,string SC){
            ofstream out("suppliers.txt",ios::app);
            if(!out){
                cerr<<"\nError opening file for writing!\n";
                return;
            }

            out<<SId<<","<<SN<<","<<SC<<endl;
            out.close();
            cout<<"Supplier added successfully!\n";
        }

        void ViewSuppliers(){
            vector<Supplier>SupDetails;
            ifstream in("suppliers.txt");
            if(!in){
                cerr<<"\nError opening file Reading!";
                return;
            }

            string SupNam,SupCont;
            int SupId;
            while(in>>SupId){
                char comma;
                in >> comma;
                getline(in,SupNam,',');
                in >> SupCont;

                SupDetails.push_back(Supplier(SupId,SupNam,SupCont));
            }

            cout << left << setw(13) << "Supplier ID"
            << setw(18) << "Supplier Name"
            << setw(15) << "Supplier Contact"<< endl;
            cout << string(60,'-') << endl;

            for(auto &Sup : SupDetails){
                cout << left << setw(13) << Sup.SuppId
                << setw(18) << Sup.SuppName
                << setw(15) << Sup.SuppContact<< endl;
            }
            in.close();
            cout << string(60,'-') << endl;
        }

};




int main(){
    Product Pro;
    Supplier S;
    int choice;
    char Cont;
    do{
    cout<<"==================== Inventory Management System ====================\n1. Add Product\n2. View All Products\n3. Search Product\n4. Update Stock\n5. Generate Bill\n6. Manage Suppliers\n7. Exit\nEnter your choice: \n";
    cin>>choice;
    switch (choice)
    {
    case 1:{
        int pId,q;
        string pname;
        float price;
        cout<<"\nEnter Product ID: ";
        cin>>pId;
        cin.ignore();
        cout<<"\nEnter Product Name: ";
        getline(cin,pname);
        cout<<"\nEnter Price: ";
        cin>>price;
        cout<<"\nEnter Quantity: ";
        cin>>q;
        
        Pro.AddProduct(pId,pname,price,q);
        break;
    }    

    case 2:
        Pro.ViewAllProducts();
        break;
    case 3:{
        cout<<"Search by\n1. Product ID\n2. Product Name\nEnter your choice: ";
        cin>>choice;
        switch (choice)
        {
        case 1:{
            int SearchId;
            cout<<"Enter Product Id: ";
            cin>>SearchId;
            Pro.SearchProductID(SearchId);
            break;
        }
        case 2:{
            string SearchName;
            cin.ignore();
            cout<<"\nEnter Product Name: ";
            getline(cin,SearchName);
            Pro.SearchProductName(SearchName);
            break;
        }
        default:
            break;
        }
        break;
    }

    case 4:{
        int SearchId,UpdateQ;
        cout<<"Enter Product ID to update: \n";
        cin>>SearchId;
        cout<<"Enter Quantity to Add: \n";
        cin>>UpdateQ;
        Pro.UpdateProducts(SearchId,UpdateQ);
        break;
    }

    case 5:{
        char Continue;
        do{
        int ProId,ProQ;
        cout<<"Enter Product ID: \n";
        cin>>ProId;
        cout<<"Enter Product Quantity: \n";
        cin>>ProQ;
        cout<<"You want to continue Y/N: ";
        cin>>Continue;
        Pro.ReduceStock(ProId,ProQ);
        }while(Continue=='y' || Continue=='Y');
        Pro.GenerateBill();
        break;
    }

    case 6:{
        do{
        cout<<"\n===== Manage Suppliers =====\n1. Add Supplier\n2. View Suppliers\n3. Back to Main Menu\nEnter your choice: ";
        cin>>choice;
        switch (choice)
        {
        case 1:{
            int SupId;
            string SupName,SupCont;
            cout<<"\nEnter Supplier ID: ";
            cin>>SupId;
            cin.ignore();
            cout<<"\nEnter Supplier Name: ";
            getline(cin,SupName);
            cout<<"\nEnter Supplier Contact:";
            getline(cin,SupCont);
            S.AddSupplier(SupId,SupName,SupCont);
            break;
        }
        case 2:
            S.ViewSuppliers();
            break;
            
        default:
            break;
        }
    }while (choice<3);
   
    
    }
    
    default:
        break;
    }
    
    cout<<"\nYou want to continue!- Y/N: ";
    cin>>Cont;
    }while(choice<7 && Cont == 'y' || Cont == 'y');
    cout<<endl<<string(20,'-')<<endl<<"ThankYou!"<<endl<<string(20,'-')<<endl;
    
}