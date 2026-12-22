#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
using namespace std;

const short int Max_Order_Num = 3;

// My storage 
int panadolStorage = 50;
int brufenStorage = 50;
int augmentinStorage = 50;
int vitmenCStorage = 50;
int cetirizineStorage = 50;

// order information
int order[Max_Order_Num];
int orderQuantity[Max_Order_Num];
double orderPrice [Max_Order_Num];
int orderCount = 0;

//customer information 
string custmorName;


//prototype for functions
void mainPage ();
int userChoiceMainPage ();

void orderMenu ();
void AddOrder ();
double Price (int orderNum, int quantity);
void custmorInfo ();
int creatBillID ();
void CustmorBill ();

void showStorage ();
void addToStorage ();
void decreasingStorage (int& storage, int quantity);
void increasingStorage (int& storage, int quantity);


void exitProgram ();


int main ()
{
    int input;
    while (true)
    {
        system("cls");
        cout << "==========================================" << endl;
        cout << "         Welcome to our pharmacy \n";
        cout << "========================================== \n" << endl;
        cout << "========================================== " << endl;
        cout << "Press 1 or 2 : " << endl;
        cout << " 1- GO TO Main Page " << endl;
        cout << " 2- Exit" << endl;
        cout << "==========================================" << endl;
        cin >> input;
        while (input != 1 && input != 2)
        {
            cout << "Press 1 or 2 : ";
            cin >> input;
        }
        switch (input)
        {
            case 1 :
                 mainPage ();
                 break;
            case 2 :
                 exitProgram ();
                 return 0;
        }  
    }
    
}

void mainPage ()
{
    while (true)
    {
        system("cls");
        cout << "==========================================" << endl;
        cout << "         Pharmacy Main Page \n";
        cout << "========================================== \n" << endl;
    
        cout << "     Please Enter your choice : \n";
        cout << " ________________________________________\n";
        cout << "| 1-Order menu                           |\n";
        cout << "| 2-Show storage                         |\n";
        cout << "| 3-Add to storage                       |\n";
        cout << "| 4-Go back                              |\n";
        cout << "|________________________________________|\n";
     int choice =  userChoiceMainPage ();
     if (choice == 1)
        return;
    }
    

}

int userChoiceMainPage ()
{
       int userChoice;
        cin >> userChoice;
        switch (userChoice)
        {
            case 1 : 
                orderMenu ();
                break;

            case 2 :
                showStorage();
                break;
        
            case 3 :
                addToStorage ();
                break;
        
            case 4 :
                return 1;

            default :
            cout << "FROM (1-4), please Enter your choice again : " << endl;
        
        } 
   return 0;
}

void orderMenu ()
{
    system("cls");
    char choiceOrderMenu;
    
    cout << "* * * * * * * order Menu * * * * * * * * * " << endl;
    cout << "          Available Medicines" << endl;
    cout << " _______________________________________\n";
    cout << "| 1-Panadol          500 RY             |\n";
    cout << "| 2-Brufen           700 RY             |\n";
    cout << "| 3-Augmentin        2500 RY            |\n";
    cout << "| 4-vitamin C        1000 RY            |\n";
    cout << "| 5-Certirzine       600 RY             |\n";
    cout << "|_______________________________________|\n" << endl;
    cout << "press A to add an order or B to back to the Main Page : ";
    
       cin >> choiceOrderMenu;
        choiceOrderMenu = toupper(choiceOrderMenu);
        while ( choiceOrderMenu != 'A' && choiceOrderMenu != 'B')
        {
            cout << "Enter A OR B : " << endl;  
            cin >> choiceOrderMenu;
            choiceOrderMenu = toupper(choiceOrderMenu);
        }

        switch (choiceOrderMenu)
        {
            case 'A':
                AddOrder();
                break;

            case 'B':
                return; // back to main page
                
        } 
   
}

void AddOrder ()
{
    char addNewOrder;
    bool confirmedPreviousOrders = false;

   for (int i = 0 ; i < Max_Order_Num ; i++)
   {
        /*checking the user's input, it must be the numbers between 1-5 
        and reask the user to enter a valid value;*/

        do
        {
            cout << "________________________________________ " << endl;
            cout << "  Please Enter Medicine Number (1-5) : ";
            cin >> order[i];

            if (order[i] < 1 || order[i] > 5)
             {
                cout << "____________________________________" << endl;
                cout << "Enter from (1-5): " << endl;
             }
        } while (order[i] < 1 || order[i] > 5);

        bool soldOut = false;

        switch (order[i])
        {
            case 1:
                if (panadolStorage == 0)
                soldOut = true;
                break;

            case 2:
                if (brufenStorage == 0)
                soldOut = true;
                break;

            case 3:
                if (augmentinStorage == 0)
                soldOut = true;
                break;

            case 4:
                if (vitmenCStorage == 0)
                soldOut = true;
                break;

            case 5:
                if (cetirizineStorage == 0)
                soldOut = true;
                break;
        }

        if (soldOut)
        {
            cout << "\n Sorry, This medicine is SOLD OUT " << endl;

            // CASE 1: No previous orders
            if (orderCount == 0)
            {
                cout << "Would you like to order another medicine? (Y/N): ";
                cin >> addNewOrder;
                addNewOrder = toupper(addNewOrder);

                while (addNewOrder != 'Y' && addNewOrder != 'N')
                {
                    cout << "Please enter Y or N: ";
                    cin >> addNewOrder;
                    addNewOrder = toupper(addNewOrder);
                }

                if (addNewOrder == 'Y')
                {
                    i--;
                    continue;
                }
                else
                {
                    return;
                }
            }

            // CASE 2: There are previous orders
            else
            {
                char choice;

                cout << "\n What would you like to do? \n";;
                cout << "Y - Order another medicine\n";
                cout << "C - Confirm previous orders only\n";
                cout << "N - Cancel the entire order\n";
                cout << "Your choice: ";

                cin >> choice;
                choice = toupper(choice);

                while (choice != 'Y' && choice != 'C' && choice != 'N')
                {
                    cout << "Please enter Y, C or N: ";
                    cin >> choice;
                    choice = toupper(choice);
                }

                if (choice == 'Y')
                {
                    i--;
                    continue;
                }

                else if (choice == 'C')
                {
                    confirmedPreviousOrders = true;
                    break;
                }

                else if (choice == 'N')
                {
                    // Restore all previous orders
                    for (int j = 0; j < orderCount; j++)
                    {
                        switch (order[j])
                        {
                            case 1:
                                increasingStorage(panadolStorage, orderQuantity[j]);
                                break;

                            case 2:
                                increasingStorage(brufenStorage, orderQuantity[j]);
                                break;

                            case 3:
                                increasingStorage(augmentinStorage, orderQuantity[j]);
                                break;

                            case 4:
                                increasingStorage(vitmenCStorage, orderQuantity[j]);
                                break;

                            case 5:
                                increasingStorage(cetirizineStorage, orderQuantity[j]);
                                break;
                        }
                    }

                    orderCount = 0;
                    cout << "\n All orders have been cancelled \n";
                    return;
                }
            }
        }
     
        
        cout << "________________________________________ " << endl;
        cout << "  Please Enter medicine quantity: ";
        cin >> orderQuantity[i]; 


        //check if there is enough amount in the storage and if the amount doesn't equal 0 or a negitive number.
        switch ( order [i])
        {
            case 1 :
                while ( orderQuantity[i] <= 0 || orderQuantity[i] > panadolStorage  )
                {
                    if (orderQuantity[i] <= 0)
                    {
                        cout << "_____________________________________________ " << endl;
                        cout << "Quantity must be greater than zero: ";
                        cin >> orderQuantity[i]; 
                    }
                         
                    else if (orderQuantity[i] > panadolStorage )
                    {
                        cout << "________________________________________ " << endl;
                        cout << "Sorry, no enough quantity." << endl;
                        cout << "the avaluable amount : " << panadolStorage << endl;
                        cout << "Please Enter quantity again: ";
                        cin >> orderQuantity[i]; 
                    }
                         
                } 
                decreasingStorage(panadolStorage, orderQuantity[i]);
                break;

            case 2 :
                while (orderQuantity[i] <= 0 || orderQuantity[i] > brufenStorage )
                {
                    if (orderQuantity[i] <= 0)
                    {
                        cout << "_________________________________________________ " << endl;
                       cout << "Quantity must be greater than zero: ";
                       cin >> orderQuantity[i];     
                    } 
                        
                     else if (orderQuantity[i] > brufenStorage )
                    {
                        cout << "___________________________________________" << endl;
                        cout << "Sorry, no enough quantity." << endl;
                        cout << "the avaluable amount : " << brufenStorage << endl;
                        cout << "Please Enter quantity again: ";
                        cin >> orderQuantity[i]; 
                    }
                }

                decreasingStorage(brufenStorage, orderQuantity[i]);
                break;
              
            case 3 :
                while (orderQuantity[i] <= 0 || orderQuantity[i] > augmentinStorage)
                {
                    if (orderQuantity[i] <= 0)
                    {
                        cout << "______________________________________________ " << endl;
                        cout << "Quantity must be greater than zero: ";
                        cin >> orderQuantity[i];
                        
                    }
                    else if (orderQuantity[i] > augmentinStorage)
                    {
                        cout << "______________________________________________ " << endl;
                        cout << "Sorry, no enough quantity." << endl;
                        cout << "the avaluable amount : " << augmentinStorage << endl;
                        cout << "Please Enter quantity again: ";
                        cin >> orderQuantity[i];  
                        
                    }   
                }

                decreasingStorage(augmentinStorage, orderQuantity[i]);
                break;

            case 4 :
                while (orderQuantity[i] <= 0 || orderQuantity[i] > vitmenCStorage )
                {
                    if (orderQuantity[i] <= 0)
                    {
                        cout << "_______________________________________________ " << endl;
                        cout << "Quantity must be greater than zero,Try again: ";
                        cin >> orderQuantity[i];
                        
                         
                    }
                    
                          
                   else if (orderQuantity[i] > vitmenCStorage )
                   {
                        cout << "________________________________________ " << endl;
                        cout << "Sorry, no enough quantity." << endl;
                        cout << "the avaluable amount : " << vitmenCStorage << endl;
                        cout << "Please Enter quantity again: ";
                        cin >> orderQuantity[i];
                         
                   }
                } 

                decreasingStorage(vitmenCStorage, orderQuantity[i]);
                break;       
                    
            case 5 :
                while (orderQuantity[i] <= 0 || orderQuantity[i] > cetirizineStorage )
                {
                    if (orderQuantity[i] <= 0)
                    {
                        cout << "_______________________________________________ " << endl;
                        cout << "Quantity must be greater than zero, Try again: ";
                        cin >> orderQuantity[i];
                        
                        
                    }
                          
                    else if  (orderQuantity[i] > cetirizineStorage )
                    {
                        cout << "________________________________________ " << endl;
                        cout << "Sorry, no enough quantity." << endl;
                        cout << "the avaluable amount : " << cetirizineStorage << endl;
                        cout << "Please Enter quantity again: ";
                        cin >> orderQuantity[i]; 
                       
                    }
                } 

                decreasingStorage(cetirizineStorage, orderQuantity[i]);
                break;    
              
        }
        
        // calculate the price
        orderPrice[i] = Price (order[i], orderQuantity[i]);

        orderCount++;
        cout << "Order added successfully!\n";


        cout << "________________________________________ " << endl;
        cout << "Would you like another medicine? (Y/N): " ;
        cin >> addNewOrder;
        addNewOrder = toupper(addNewOrder);
         
        while (addNewOrder != 'Y' && addNewOrder != 'N' )
        {
            cout << "Please enter Y or N: " ;
             cin >> addNewOrder;
             addNewOrder = toupper(addNewOrder);
        }

        if (addNewOrder == 'N' )
                break;

        if (orderCount == Max_Order_Num)
        {
            cout << "_______________________________________________________ " << endl;
            cout << "Sorry, the maximum number of orders has been reached" << endl;
            cout << "Your bill will be generated automatically." << endl;
            cout << "_______________________________________________________ \n" << endl;
            break;
        }
        
    }

    // confirm the order before decreasing the storage and printing the bill
    if (!confirmedPreviousOrders)
    {
        char confirm;

        cout << "Do you want to confirm this order? (Y/N): ";
        cin >> confirm;

        confirm = toupper(confirm);

        while (confirm != 'Y' && confirm != 'N')
        {
            cout << "Please enter Y or N: ";
            cin >> confirm;
            confirm = toupper(confirm);
        }

        if (confirm == 'N')
        {
            for (int i = 0; i < orderCount; i++)
            {
                switch (order[i])
                {
                    case 1:
                        increasingStorage(panadolStorage, orderQuantity[i]);
                        break;

                    case 2:
                        increasingStorage(brufenStorage, orderQuantity[i]);
                        break;

                    case 3:
                        increasingStorage(augmentinStorage, orderQuantity[i]);
                        break;

                    case 4:
                        increasingStorage(vitmenCStorage, orderQuantity[i]);
                        break;

                    case 5:
                        increasingStorage(cetirizineStorage, orderQuantity[i]);
                        break;
                }
            }

            orderCount = 0; // reset the order count to 0
            cout << "Order cancelled.\n";
            return;
        }
    }

    // if order is confirmed show the bill 
    CustmorBill();

   char choiceMenu;
   cout << "Press any letter to back to the Main Page :";
   cin >> choiceMenu;
        
    
}

double Price (int orderNum, int quantity)
{
    //price
    const double Panadol_Price = 500;
    const double Brufen_Price = 700;
    const double  Augmentin_Price = 2500;
    const double VitmenC_Price = 1000;
    const double Cetirizine_Price = 600;

    switch (orderNum)
    {
        case 1 :
          return Panadol_Price * quantity;
          
        case 2 :
          return Brufen_Price * quantity;
          
        case 3 :
          return Augmentin_Price * quantity;
          
        case 4 :
          return VitmenC_Price * quantity;
          
        case 5 :
          return Cetirizine_Price * quantity;
           
        default :
          return 0;
    }
}

// recored customer name
void custmorInfo ()
{
    
    cout << "__________________________________________" << endl;
    cout << "Enter your name please: ";

    getline(cin >> ws, custmorName);

    while (custmorName.empty())
    {
        cout << "Name cannot be empty. Try again: ";
        getline(cin >> ws, custmorName);
    }
}


// create bill ID
int creatBillID ()
{
    static int billID = 80100;
    billID += 1 ;
    return billID;

}

//creating and showing the bill
void CustmorBill ()
{
    
    string orderName[Max_Order_Num];
    double total = 0;
    custmorInfo ();
    
    system("cls");
    int billID = creatBillID ();
    
        cout << " _______________________________________" << endl;
        cout << "|            PHARMACY BILL              |" << endl;
        cout << "|_______________________________________|" << endl;
        cout << "  Medicine       Quantity       Price"     << endl;
        cout << "----------------------------------------" << endl;
    
    // print the name of the item 
    for (int i = 0 ; i < orderCount ; i++)
    {
        switch (order [i])
        {
            case 1 :
               orderName[i] = "Panadol";
               break;
        case 2 :
               orderName[i] = "Brufen";
               break;
        case 3 :
               orderName[i] = "Augmentin";
               break;
        case 4 :
               orderName[i] = "VitmenC";
               break;
        case 5 :
               orderName[i] = "Cetirizine";
               break; 
        }
        
        // calucate the total price
        total += orderPrice [i];
        
       cout << orderName[i] << "          "
     << orderQuantity[i] << "             "
     << orderPrice[i] << endl;
    }

    cout << " _______________________________________" << endl;
    cout << "   Total price    :   " << total  << endl;
    cout << "    customer      :    " << custmorName << endl;
    cout << "    BILL ID       :   " << billID  << endl;
    cout << "________________________________________" << endl;

    
    cout << "============================================\n";
    cout << "       Thank you for your purchase!\n";
    cout << "============================================\n";

    // after each call for this function the orderCount varaiable must reset to 0
    orderCount = 0;
}

void showStorage ()
{
    system("cls");
    char press;
    cout << "=========================================" << endl;
    cout << "               STORAGE                   " << endl;
    cout << "=========================================" << endl;
    cout << "Panadol Storage    :   " << panadolStorage   << endl;
    cout << "Brufen Storage     :   " << brufenStorage    << endl;
    cout << "Augmentin Storage  :   " << augmentinStorage << endl;
    cout << "VitmenC Storage    :   " << vitmenCStorage   << endl;
    cout << "Cetirizine Storage :   " << cetirizineStorage << endl;
    cout << "=========================================" << endl;
    cout << "Press any letter to go back : ";
    cin >> press; 

}

void decreasingStorage (int &storage, int quantity)
{
    storage -= quantity;
}

void increasingStorage (int &storage, int quantity)
{
    storage += quantity;
}

void addToStorage ()
{
    system("cls");
    int storageItem;
    cout << "* * * * * * * * * * * * * * * *" << endl;
    cout << "* ADD TO (1-5) :              *" << endl;
    cout << "* 1-Panadol                   *" << endl;
    cout << "* 2-Brufen                    *" << endl;
    cout << "* 3-Augmentin                 *" << endl;
    cout << "* 4-vitamin C                 *" << endl;
    cout << "* 5-Certirzine                *" << endl;
    cout << "* * * * * * * * * * * * * * * *" << endl;
    cout << "Item : ";
    cin >> storageItem;

    while (storageItem < 1 || storageItem > 5)
    {
        cout <<"Invalid item !!" << endl;
        int tryAgain;

        // reask the user to Enter a valid item's number or cancel and go back
        cout << "Press 1 to Try again or 2 to cancel : ";
        cin >> tryAgain;

        if (tryAgain == 1)
        {
            cout << "ADD TO (1-5): ";
            cin >> storageItem;
        }
        else if (tryAgain == 2)
        {
            return; // Go back to the main page.
        }
        else
        {
            cout << "Invalid choice! Please enter 1 or 2." << endl;
        }
    }


     int quantity;
      do
      {
        cout << "Please Enter quantity : ";
        cin >> quantity;

        if (quantity <= 0 )
           cout << "Quantity must be greater than zero : " << endl;
      } while (quantity <= 0 );
      

      switch (storageItem)
      {
        case 1 :
             increasingStorage (panadolStorage, quantity);
             break;
        case 2 :
             increasingStorage (brufenStorage, quantity);
             break;
        case 3 :
             increasingStorage (augmentinStorage, quantity);
             break;
        case 4 :
             increasingStorage (vitmenCStorage, quantity);
             break;
        case 5 :
             increasingStorage (cetirizineStorage, quantity);
             break;       
      }

      cout << "* * * * * * * * * * * * * * * * * * * * " << endl;
      cout << "*    Storage updated successfully!    * " << endl;
      cout << "* * * * * * * * * * * * * * * * * * * * " << endl;

     char press;
     cout << "Press any letter to go back :  ";
     cin >> press;
        
    
}
void exitProgram()
{
    system("cls");
    cout << "* * * * * * * * * * * * * * * * * * * * *" << endl;
    cout << "*   Thank you for visiting our pharmacy *" << endl;
    cout << "*            Have a good day            *" << endl;
    cout << "* * * * * * * * * * * * * * * * * * * * *" << endl;
}
