#include<iostream>
#include<queue>
#include<string>
using namespace std;
struct Node
{
	int id;
	string name;
	int stock_quantities;
	Node* next;
};
struct Request
{
	int id;
	string name;
	int quentity;
	string optype;
};
class ManagementSystem
{
private:
	void DisplayScreen(string msg)
	{
		cout << "\t\t\t\t================================\n";
		cout << "\t\t\t\t\t  "<<msg<<"\n";
		cout << "\t\t\t\t================================\n";
	}
	int ReadID()
	{
		cout << "Enter product id: ";
		int id;
		cin >> id;
		return id;
	}
	Node* IsFound(Node* node, int id)
	{
		Node* current = node;
		while (current != NULL)
		{
			if (current->id == id)
			{
				return current;
			}
			current = current->next;
		}
		return NULL;
	}
	bool Import(Node*& head, queue<Request>& r)
	{
		DisplayScreen("Import");
		Node* current = IsFound(head, r.front().id);
		if (current == NULL)
		{
			cout << "Product with id = " << r.front().id << " not found\n\n";
			return false;
		}
		current->stock_quantities += r.front().quentity;
		cout << "Done successfully! current quentity = " << current->stock_quantities << "\n\n";
		return true;

	}
	bool Export(Node* head, queue<Request>& r)
	{
		bool ok = false;
		DisplayScreen("Export");
		Node* current = IsFound(head, r.front().id);
		if (current == NULL)
		{
			cout << "Product with id = " << r.front().id << " not found\n";
			return ok;
		}
		else if (current->stock_quantities >= r.front().quentity)
		{
			ok = true;
			current->stock_quantities -= r.front().quentity;
			cout << "Done successfully! current quentity = " << current->stock_quantities << "\n\n";
		}
		else
			cout << "Quentity you want to exxport exceed available\n";
		return ok;
	}
	string ConvertRequestToLine(Request& r, int count, bool ok)
	{
		string line = "";
		line += "Request: " + to_string(count) + ": | " + r.optype + " | " + "product ID: " +
			to_string(r.id) + " | " "Quentity: " + to_string(r.quentity) + " | " + (ok == true ? "Success" : "Failed") + "\n";
		return line;
	}
	void PrintProductInfo(Node* p)
	{
		cout << "Product Name: " << p->name << "\n";
		cout << "Product Quentity: " << p->stock_quantities << "\n";
		cout << "Product id: " << p->id << "\n\n";
	}

	int count = 0;
	void AddProduct(Node *&head)
	{
		Node* newnode = new Node();
		DisplayScreen("Add product");
		cout << "Enter Product Name: ";
		cin >> newnode->name;
		do
		{
		   newnode->id=ReadID();
		} while (IsFound(head, newnode->id)!=NULL);
		cout << "Enter Stock Quentity: ";
		cin >> newnode->stock_quantities;
		newnode->next = head;
		 head=newnode;
		 cout << "\nProduct is added successfully\n\n";
		count++;
	}
	void DisplayProducts(Node *head)
	{
		Node* current = head;
		DisplayScreen("Display products");
		int count = 1;
		while (current != NULL)
		{
			cout << "Product " << count << ":\n";
			PrintProductInfo(current);
			current = current->next;
			count++;
		}
	}
	
	void SearchForProduct(Node* head)
	{
		DisplayScreen("Search for product");
		int id = ReadID();
		Node* current = IsFound(head,id);
			if (current!=NULL)
			{
				
				cout << "_____________________________________________________________\n";
				cout << "Product Name: " << current->name << "\n";
				cout << "Product Quentity: " << current->stock_quantities << "\n";
				cout << "_____________________________________________________________\n\n";
				return;
			}
		cout << "Product isn't found\n";
	}
	void UpdateProductDetails(Node *head)
	{
		DisplayScreen("Update product");
		int id = ReadID();
		Node* current = IsFound(head,id);
		if (current != NULL)
		{
			PrintProductInfo(current);
			cout << "Enter Product Name: ";
			cin >> current->name;
			cout << "Enter Product Quentity: ";
			cin >> current->stock_quantities;
			cout << "Product updated successfully\n";
			cout << "====================================================\n\n";
		}
		else
			cout << "Product with id = " << id << " not found\n";
	}
	void CreateRequest(queue<Request>&requests)
	{
		Request r;
		int choice;
		cout << "[1]:import [2]:export: ";
		cin >> choice;
		r.optype= choice == 1 ? "import" : "export";
		r.id = ReadID();
		cout << "Enter  quntity for "<<r.optype<<": ";
		cin >> r.quentity;
		requests.push(r);
		cout << "Request is added to the queue\n";
	}
	
	queue<string> ProcessRequests(queue<Request>&requests,Node *&head)
	{
		
		queue<string>summery;
		int count = 1;
		while(!requests.empty())
		{
			bool ok = true;
			if (requests.front().optype == "import")
			ok=	Import(head,requests);
			else if (requests.front().optype == "export")
				ok=Export(head,requests);
			string line=ConvertRequestToLine(requests.front(), count,ok);
			summery.push(line);
			count++;
			requests.pop();
		} 
		return summery;
	}
	void PrintSummeryIMAndEx(queue<string>&summery)
	{
		while (!summery.empty())
		{
			cout << summery.front();
			summery.pop();
		}
	}
	void Sort(Node *head)
	{
		if (head == NULL)
			return;
		bool flag ;
		while (true)
		{
			flag = false;
			Node* current = head;
			while (current->next != NULL)
			{
				if (current->id > current->next->id)
				{
					flag = true;
					swap(current->id, current->next->id);
					swap(current->name, current->next->name);
					swap(current->stock_quantities, current->next->stock_quantities);
				}
				current = current->next;	
			}
			if (!flag)
				break;
		 }
	}
	void DisplayLowStock(Node *head)
	{
		DisplayScreen("Low stock products");
		bool flag = false;
		Node* current = head;
		while (current != NULL)
		{
			if (current->stock_quantities <= 50)
			{
				PrintProductInfo(current);
				flag = true;
			}
			current = current->next;
		}
		if(!flag)
			cout << "No low stock products\n";
	}
	enum enChoice
	{
		addproduct = 1, displayproducts = 2, searchproduct = 3, updateproduct = 4,
		createrequest = 5, processrequests = 6, sortproducts = 7, lowstock = 8, exitprogram = 9
	};

	void DrawMainScreen()
	{
		cout << "\t\t\t\t========================================\n";
		cout << "\t\t\t\t\t Inventory Management System\n";
		cout << "\t\t\t\t========================================\n";
		cout << "\t\t\t\t [1]: Add Product\n";
		cout << "\t\t\t\t [2]: Display Products\n";
		cout << "\t\t\t\t [3]: Search for Product\n";
		cout << "\t\t\t\t [4]: Update Product Details\n";
		cout << "\t\t\t\t [5]: Create Import/Export Request\n";
		cout << "\t\t\t\t [6]: Process Requests\n";
		cout << "\t\t\t\t [7]: Sort Products by ID\n";
		cout << "\t\t\t\t [8]: Display Low Stock Products\n";
		cout << "\t\t\t\t [9]: Exit\n";
		cout << "\t\t\t\t========================================\n";
	}

	enChoice ReadChoice()
	{
		int choice;
		while (true)
		{
			cout << "\t\t\t\t Enter your choice from 1 to 9: ";
			cin >> choice;
			if (cin.fail())
			{
				cin.clear();
				cin.ignore(1000, '\n');
				continue;
			}
			if (choice >= 1 && choice <= 9)
				return (enChoice)choice;
		}
	}

	public:
	void Run()
	{
		Node* head = NULL;
		queue<Request> requests;
		enChoice choice;
		do
		{
			system("cls");
			DrawMainScreen();
			choice = ReadChoice();
			system("cls");
			switch (choice)
			{
			case enChoice::addproduct:
				AddProduct(head);
				break;
			case enChoice::displayproducts:
				DisplayProducts(head);
				break;
			case enChoice::searchproduct:
				SearchForProduct(head);
				break;
			case enChoice::updateproduct:
				UpdateProductDetails(head);
				break;
			case enChoice::createrequest:
				CreateRequest(requests);
				break;
			case enChoice::processrequests:
			{
				queue<string> summery = ProcessRequests(requests, head);
				PrintSummeryIMAndEx(summery);
				break;
			}
			case enChoice::sortproducts:
				Sort(head);
				cout << "Products sorted successfully\n";
				break;
			case enChoice::lowstock:
				DisplayLowStock(head);
				break;
			case enChoice::exitprogram:
				cout << "Program ended\n";
				break;
			}
			if (choice != enChoice::exitprogram)
			{
				cout << "\nPress any key to go back to main menu....\n";
				system("pause>0");
			}
		} while (choice != enChoice::exitprogram);
	}

};
int main()
{
	ManagementSystem s1;
	s1.Run();
}