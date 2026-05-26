// Inventory Management System

#include<iostream>
#include<fstream>
#include<cstdio>

using namespace std;

// Product Structure
struct Product
{
    int productID;
    string productName;
    int quantity;
    double price;
};

// Function Declarations
void registerUser();
bool login();

void addProduct();
void viewProducts();
void searchProduct();
void updateProduct();
void deleteProduct();

void sellProduct();
void purchaseProduct();
void viewTransactions();

// Main Function
int main()
{
    int choice;

    cout<<"========== Inventory Management System ==========\n";

    // Login/Register Menu
    while(true)
    {
        cout<<"\n1. Register";
        cout<<"\n2. Login";
        cout<<"\n3. Exit";

        cout<<"\n\nEnter Choice: ";
        cin>>choice;

        if(choice == 1)
        {
            registerUser();
        }

        else if(choice == 2)
        {
            if(login())
            {
                cout<<"\nLogin Successful.\n";

                int menuChoice;

                // Main Inventory Menu
                while(true)
                {
                    cout<<"\n========== MAIN MENU ==========";
                    cout<<"\n1. Add Product";
                    cout<<"\n2. View Products";
                    cout<<"\n3. Search Product";
                    cout<<"\n4. Update Product";
                    cout<<"\n5. Delete Product";
                    cout<<"\n6. Sell Product";
                    cout<<"\n7. Purchase Product";
                    cout<<"\n8. View Transactions";
                    cout<<"\n9. Logout";

                    cout<<"\n\nEnter Choice: ";
                    cin>>menuChoice;

                    if(menuChoice == 1)
                    {
                        addProduct();
                    }

                    else if(menuChoice == 2)
                    {
                        viewProducts();
                    }

                    else if(menuChoice == 3)
                    {
                        searchProduct();
                    }

                    else if(menuChoice == 4)
                    {
                        updateProduct();
                    }

                    else if(menuChoice == 5)
                    {
                        deleteProduct();
                    }

                    else if(menuChoice == 6)
                    {
                        sellProduct();
                    }

                    else if(menuChoice == 7)
                    {
                        purchaseProduct();
                    }

                    else if(menuChoice == 8)
                    {
                        viewTransactions();
                    }

                    else if(menuChoice == 9)
                    {
                        cout<<"\nLogged Out Successfully.\n";
                        break;
                    }

                    else
                    {
                        cout<<"\nInvalid Choice.\n";
                    }
                }
            }

            else
            {
                cout<<"\nInvalid Username or Password.\n";
            }
        }

        else if(choice == 3)
        {
            cout<<"\nProgram Closed.\n";
            break;
        }

        else
        {
            cout<<"\nInvalid Choice.\n";
        }
    }

    return 0;
}

// Register Function
void registerUser()
{
    string username, password;
    string existingUsername, existingPassword;

    bool duplicate = false;

    ifstream checkFile("users.txt");

    cout<<"\nEnter Username: ";
    cin>>username;

    // Duplicate Username Check
    while(checkFile >> existingUsername >> existingPassword)
    {
        if(username == existingUsername)
        {
            duplicate = true;
            break;
        }
    }

    checkFile.close();

    if(duplicate)
    {
        cout<<"\nUsername Already Exists.\n";
        return;
    }

    cout<<"Enter Password: ";
    cin>>password;

    ofstream file("users.txt", ios::app);

    file<<username<<" "<<password<<endl;

    file.close();

    cout<<"\nRegistration Successful.\n";
}

// Login Function
bool login()
{
    string username, password;
    string fileUsername, filePassword;

    ifstream file("users.txt");

    cout<<"\nEnter Username: ";
    cin>>username;

    cout<<"Enter Password: ";
    cin>>password;

    while(file >> fileUsername >> filePassword)
    {
        if(username == fileUsername && password == filePassword)
        {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// Add Product Function
void addProduct()
{
    Product p;

    int existingID;

    string temp, tempName, tempQuantity, tempPrice;

    bool duplicate = false;

    ifstream checkFile("products.txt");

    cout<<"\nEnter Product ID: ";
    cin>>p.productID;

    // Duplicate Product ID Check
    while(getline(checkFile, temp, '|'))
    {
        if(temp == "")
        {
            break;
        }

        existingID = atoi(temp.c_str());

        getline(checkFile, tempName, '|');
        getline(checkFile, tempQuantity, '|');
        getline(checkFile, tempPrice);

        if(existingID == p.productID)
        {
            duplicate = true;
            break;
        }
    }

    checkFile.close();

    if(duplicate)
    {
        cout<<"\nProduct ID Already Exists.\n";
        return;
    }

    cin.ignore();

    cout<<"Enter Product Name: ";
    getline(cin, p.productName);

    cout<<"Enter Quantity: ";
    cin>>p.quantity;

    cout<<"Enter Price: ";
    cin>>p.price;

    ofstream file("products.txt", ios::app);

    file<<p.productID<<"|"
        <<p.productName<<"|"
        <<p.quantity<<"|"
        <<p.price<<endl;

    file.close();

    cout<<"\nProduct Added Successfully.\n";
}

// View Products Function
void viewProducts()
{
    ifstream file("products.txt");

    string id, name, quantity, price;

    cout<<"\n========== PRODUCT LIST ==========\n";

    while(getline(file, id, '|'))
    {
        getline(file, name, '|');
        getline(file, quantity, '|');
        getline(file, price);

        cout<<"\nProduct ID: "<<id;
        cout<<"\nProduct Name: "<<name;
        cout<<"\nQuantity: "<<quantity;
        cout<<"\nPrice: "<<price;

        // Low Stock Alert
        if(atoi(quantity.c_str()) < 5)
        {
            cout<<"\nLow Stock Warning!";
        }

        cout<<"\n--------------------------------";
    }

    file.close();
}

// Search Product Function
void searchProduct()
{
    int searchID;
    int productID;

    string id, name, quantity, price;

    bool found = false;

    ifstream file("products.txt");

    cout<<"\nEnter Product ID to Search: ";
    cin>>searchID;

    while(getline(file, id, '|'))
    {
        productID = atoi(id.c_str());

        getline(file, name, '|');
        getline(file, quantity, '|');
        getline(file, price);

        if(productID == searchID)
        {
            cout<<"\nProduct Found:\n";

            cout<<"\nProduct ID: "<<productID;
            cout<<"\nProduct Name: "<<name;
            cout<<"\nQuantity: "<<quantity;
            cout<<"\nPrice: "<<price;

            found = true;
            break;
        }
    }

    file.close();

    if(!found)
    {
        cout<<"\nProduct Not Found.\n";
    }
}

// Update Product Function
void updateProduct()
{
    int updateID;
    int productID;

    string id, name, quantity, price;

    bool found = false;

    ifstream file("products.txt");
    ofstream tempFile("temp.txt");

    cout<<"\nEnter Product ID to Update: ";
    cin>>updateID;

    cin.ignore();

    while(getline(file, id, '|'))
    {
        productID = atoi(id.c_str());

        getline(file, name, '|');
        getline(file, quantity, '|');
        getline(file, price);
        
        // Store original values
        string newName = name;
        string newQuantity = quantity;
        string newPrice = price;

        if(productID == updateID)
        {
            found = true;
			
			int choice;
			
            while (true)
            {
            	cout<<"\nChoose: ";
            	cout<<"\n1. Update Name";
            	cout<<"\n2. Update Quantity";
            	cout<<"\n3. Update Price";
            	cout<<"\n4. Exit";
            	
            	cout<<"\n\nEnter Choice: ";
                cin>>choice;
            	
            	if (choice == 1)
            	{
            		cout<<"\nEnter New Product Name: ";
            		cin.ignore();
            		getline(cin, newName);
				}
				
				else if (choice == 2)
				{
					cout<<"Enter New Quantity: ";
					cin.ignore();
            		getline(cin, newQuantity);
				}
				
				else if (choice == 3)
				{
					cout<<"Enter New Price: ";
					cin.ignore();
          			getline(cin, newPrice);
				}
				
				else if (choice == 4)
				{
					cout<<"\nExiting...\n";
					break;
				}
				
				else 
				{
					cout<<"\nInavalid choice.\n";
				}
            	
			}
			
        }

        tempFile<<productID<<"|"
                <<newName<<"|"
                <<newQuantity<<"|"
                <<newPrice<<endl;
    }

    file.close();
    tempFile.close();

    remove("products.txt");
    rename("temp.txt", "products.txt");

    if(found)
    {
        cout<<"\nProduct Updated Successfully.\n";
    }

    else
    {
        cout<<"\nProduct Not Found.\n";
    }
}

// Delete Product Function
void deleteProduct()
{
    int deleteID;
    int productID;

    string id, name, quantity, price;

    bool found = false;

    ifstream file("products.txt");
    ofstream tempFile("temp.txt");

    cout<<"\nEnter Product ID to Delete: ";
    cin>>deleteID;

    while(getline(file, id, '|'))
    {
        productID = atoi(id.c_str());

        getline(file, name, '|');
        getline(file, quantity, '|');
        getline(file, price);

        if(productID == deleteID)
        {
            found = true;
        }

        else
        {
            tempFile<<productID<<"|"
                    <<name<<"|"
                    <<quantity<<"|"
                    <<price<<endl;
        }
    }

    file.close();
    tempFile.close();

    remove("products.txt");
    rename("temp.txt", "products.txt");

    if(found)
    {
        cout<<"\nProduct Deleted Successfully.\n";
    }

    else
    {
        cout<<"\nProduct Not Found.\n";
    }
}

// Sell Product Function
void sellProduct()
{
    int sellID;
    int sellQuantity;
    int productID;

    string id, name, quantity, price;

    bool found = false;

    ifstream file("products.txt");
    ofstream tempFile("temp.txt");

    cout<<"\nEnter Product ID to Sell: ";
    cin>>sellID;

    cout<<"Enter Quantity to Sell: ";
    cin>>sellQuantity;

    while(getline(file, id, '|'))
    {
        productID = atoi(id.c_str());

        getline(file, name, '|');
        getline(file, quantity, '|');
        getline(file, price);

        int currentQuantity = atoi(quantity.c_str());

        if(productID == sellID)
        {
            found = true;

            if(sellQuantity > currentQuantity)
            {
                cout<<"\nNot Enough Stock.\n";
            }

            else
            {
                currentQuantity -= sellQuantity;

                ofstream transaction("transactions.txt", ios::app);

                transaction<<"Sold "<<sellQuantity
                           <<" "<<name<<endl;

                transaction.close();

                cout<<"\nProduct Sold Successfully.\n";
            }
        }

        tempFile<<productID<<"|"
                <<name<<"|"
                <<currentQuantity<<"|"
                <<price<<endl;
    }

    file.close();
    tempFile.close();

    remove("products.txt");
    rename("temp.txt", "products.txt");

    if(!found)
    {
        cout<<"\nProduct Not Found.\n";
    }
}

// Purchase Product Function
void purchaseProduct()
{
    int purchaseID;
    int purchaseQuantity;
    int productID;

    string id, name, quantity, price;

    bool found = false;

    ifstream file("products.txt");
    ofstream tempFile("temp.txt");

    cout<<"\nEnter Product ID to Purchase: ";
    cin>>purchaseID;

    cout<<"Enter Quantity to Add: ";
    cin>>purchaseQuantity;

    while(getline(file, id, '|'))
    {
        productID = atoi(id.c_str());

        getline(file, name, '|');
        getline(file, quantity, '|');
        getline(file, price);

        int currentQuantity = atoi(quantity.c_str());

        if(productID == purchaseID)
        {
            found = true;

            currentQuantity += purchaseQuantity;

            ofstream transaction("transactions.txt", ios::app);

            transaction<<"Purchased "<<purchaseQuantity
                       <<" "<<name<<endl;

            transaction.close();

            cout<<"\nStock Updated Successfully.\n";
        }

        tempFile<<productID<<"|"
                <<name<<"|"
                <<currentQuantity<<"|"
                <<price<<endl;
    }

    file.close();
    tempFile.close();

    remove("products.txt");
    rename("temp.txt", "products.txt");

    if(!found)
    {
        cout<<"\nProduct Not Found.\n";
    }
}

// View Transactions Function
void viewTransactions()
{
    ifstream file("transactions.txt");

    string transaction;

    cout<<"\n========== TRANSACTIONS ==========\n";

    while(getline(file, transaction))
    {
        cout<<transaction<<endl;
    }

    file.close();
}
