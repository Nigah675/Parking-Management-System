#include<iostream>
#include<string>
#include<fstream>
using namespace std;
//Variable Declaration
const int max_space=100;
string number_plate[max_space];
string type[max_space];
string vehicle_name[max_space];
string owner_name[max_space];
string contact_number[max_space];
int entry_hour[max_space],exit_hour[max_space];
int entry_min[max_space],exit_min[max_space];
string entry_period[max_space],exit_period[max_space];
int slot_numbers[max_space];
int vehicle_count;
//File Reading
void load_data() 
{
    ifstream file("C:/Users/hp/OneDrive/Desktop/parking_data.txt");
    if(!file) 
	{
        cout<<"No saved data found.\n";
        return;
    }
    vehicle_count=0;
    while (file>>slot_numbers[vehicle_count]) 
	{
        file.ignore();
        getline(file, number_plate[vehicle_count]);
        getline(file, type[vehicle_count]);
        getline(file, vehicle_name[vehicle_count]);
        getline(file, owner_name[vehicle_count]);
        getline(file, contact_number[vehicle_count]);
        file>>entry_hour[vehicle_count]>>entry_min[vehicle_count]>>entry_period[vehicle_count];
        file>>exit_hour[vehicle_count]>>exit_min[vehicle_count]>>exit_period[vehicle_count];
        file.ignore(); 
        vehicle_count++;
    }
    file.close();
}

//File Reading for Adding/Removing
void overwrite_file() 
{
    ofstream file("C:/Users/hp/OneDrive/Desktop/parking_data.txt");
    for (int i=0;i<vehicle_count;i++) 
	{
        file<<slot_numbers[i]<<"\n";
        file<<number_plate[i]<<"\n";
        file<<type[i]<<"\n";
        file<<vehicle_name[i]<<"\n";
        file<<owner_name[i]<<"\n";
        file<<contact_number[i]<<"\n";
        file<<entry_hour[i]<<" "<<entry_min[i]<<" "<<entry_period[i]<<"\n";
        file<<exit_hour[i]<<" "<<exit_min[i]<<" "<<exit_period[i]<<"\n";
    }
    file.close();
}

//Function to Add Vehicle
void add_vehicle()
{
	//Condition to check for full parking
	if(vehicle_count>=max_space)
	{
		cout<<"\n-----Parking is Full-----\n";
		return;
	}
	cout<<"\n--------Vehicle Registration System--------\n";
	//Number plate of Vehicle
	cout<<"\n1:Enter Number Plate of Vehcile=";
	cin>>number_plate[vehicle_count];
	//Car,Bike,Truck etc
	cout<<"\n2:Enter Type of Vehicle=";
	cin>>type[vehicle_count];
	//Full Name of Owner
	cin.ignore();
	cout<<"\n3:Enter Model and Name of Vehicle=";
	getline(cin, vehicle_name[vehicle_count]);
	cout<<"\n4:Enter Owner Name=";
	getline(cin, owner_name[vehicle_count]);
	//Conatct for Emergency
	cout<<"\n5:Enter Contact Number=";
	getline(cin, contact_number[vehicle_count]);
	//Which Time Registered
	cout<<"\n6:Enter Entry Time(Hour, Minute, AM/PM)=";
	cin>>entry_hour[vehicle_count]>>entry_min[vehicle_count]>>entry_period[vehicle_count];
	//Which Time Withdraw
	cout<<"\n7:Enter Exit Time(Hour, Minute, AM/PM)=";
	cin>>exit_hour[vehicle_count]>>exit_min[vehicle_count]>>exit_period[vehicle_count];
	//Slot Number addition
	slot_numbers[vehicle_count]=vehicle_count+1;
	//show which slot is allocated to Vehicle
	cout<<"\n-----Vehicle Successfully Added-----\n";
	cout<<"\nAdded to Slot Number#"<<slot_numbers[vehicle_count]<<"\n";
	vehicle_count++;
	overwrite_file;
}
//Function to Remove Vehicle
void remove_vehicle()
{
	//Condition to check for negative Parking
	if(vehicle_count<=0)
	{
		cout<<"\n-----Parking is Already Empty-----\n";
		return;
	}
	cout<<"\n--------Vehicle Removing System--------\n";
	int slot;
	bool found=false;
	cout<<"\nEnter Vehicle Slot# to remove Vehicle=";
	cin>>slot;
	//Loop to check each slot
	for(int j=0;j<vehicle_count;j++)
	{
		if(slot_numbers[j]==slot)
		{
			for(int i=j;i<vehicle_count-1;i++)
		    {
			   //Array Index shifting Logic
			   number_plate[i]=number_plate[i+1];
			   type[i]=type[i+1];
			   vehicle_name[i]=vehicle_name[i+1];
			   owner_name[i]=owner_name[i+1];
		       contact_number[i]=contact_number[i+1];
			   entry_hour[i]=entry_hour[i+1];
			   entry_min[i]=entry_min[i+1];
			   entry_period[i]=entry_period[i+1];
			   exit_hour[i]=exit_hour[i+1];
			   exit_min[i]=exit_min[i+1];
			   exit_period[i]=exit_period[i+1];
			   slot_numbers[i]=slot_numbers[i+1];
		    }
		    //Reduce Vehicle number
		    vehicle_count--;
		    overwrite_file(); 
		    found=true;
		    cout<<"\n----Vehicle Removed Sucessfully----\n";
		}
    }
    if(!found)
    {
    	cout<<"\n----Vehicle Not Found----\n";
    	return;
	}
}
//Function to show Occupied and Free spaces
void show_parked_vehicle()
{
	//Code to check for Authorization
	string code,correct_pass="PorTO768";
	cout<<"\nEnter Code=";
	cin>>code;
	if(code==correct_pass)
	{
		if(vehicle_count>0)
		{
			for(int j=0;j<vehicle_count;j++)
		  {
			//Info of All Vehicles
			cout<<"\n--------Vehicle #"<<slot_numbers[j]<<" --------\n";
			cout<<"\n1:Number Plate:"<<number_plate[j]<<"\n";
			cout<<"\n2:Type of Vehicle:"<<type[j]<<"\n";
			cout<<"\n3:Vehicle Name and Model:"<<vehicle_name[j]<<"\n";
			cout<<"\n4:Owner Name:"<<owner_name[j]<<"\n";
			cout<<"\n5:Contact Number:"<<contact_number[j]<<"\n";
			cout<<"\n6:Entry Time:"<<entry_hour[j]<<":"<<entry_min[j]<<" "<<entry_period[j]<<"\n";
			cout<<"\n7:Leaving Time:"<<exit_hour[j]<<":"<<exit_min[j]<<" "<<exit_period[j]<<"\n";
			cout<<"\n8:Slot Number:"<<slot_numbers[j]<<"\n";
		  }
		}
		else
		{
			cout<<"\n----No Vehicle In Parking----\n";
		}
	}
	else
	{
		cout<<"\n-----Uauthorized Access-----\n";
	}
}
//Function to Search Vehicle
void search_vehicle()
{
	int slot;
	cout<<"\n-----Vehicle Searching System-----\n";
	cout<<"\nEnter Slot Number=";
	cin>>slot;
	//Loop to Check all slots
	for(int j=0;j<vehicle_count;j++)
	{
		if(slot_numbers[j]==slot)
		{
			//Info of Searched Vehicle 
			cout<<"\n1:Number Plate:"<<number_plate[j]<<"\n";
			cout<<"\n2:Type of Vehicle:"<<type[j]<<"\n";
			cout<<"\n3:Vehicle Name and Model:"<<vehicle_name[j]<<"\n";
			cout<<"\n4:Owner Name:"<<owner_name[j]<<"\n";
			cout<<"\n5:Contact Number:"<<contact_number[j]<<"\n";
			cout<<"\n6:Entry Time:"<<entry_hour[j]<<":"<<entry_min[j]<<" "<<entry_period[j]<<"\n";
			cout<<"\n7:Leaving Time:"<<exit_hour[j]<<":"<<exit_min[j]<<" "<<exit_period[j]<<"\n";
			cout<<"\n8:Slot Number:"<<slot_numbers[j]<<"\n";
			return;
		}
		else
		{
			cout<<"\n-----Vehicle Not Found-----\n";
		}
	}
}
//24 Hour Converter
int convert24hours(int hour,string period)
{
	//Check for AM Time
	if((period=="AM" || period=="am") && hour==12)
	return 0;
	//Check For PM Time 
	else if((period=="PM" || period=="pm") && hour!=12)
	return hour+12;
	else
	return hour;
}
//Total Tax Collected
void tax_calculator()
{
	float total_tax;
	//loop to Check Car
	for(int j=0;j<vehicle_count;j++)
	{
		if(type[j]=="car" || type[j]=="Car")
		{
			float tax=5;
			int entryh=convert24hours(entry_hour[j],entry_period[j]);
			int exith=convert24hours(exit_hour[j],exit_period[j]);
			//Hour Conversion to minutes
			int entry_total=entryh*60+entry_min[j];
			int exit_total=exith*60+exit_min[j];
			int duration=exit_total-entry_total;
			if(duration>0)
			{
				float charge_car=duration*tax;
				cout<<"\nSlot #"<<slot_numbers[j]<<" Duartion is "<<duration<<" Minutes";
				cout<<"\nYou Have Been Charged="<<charge_car<<"\n";
				total_tax+=charge_car;
			}
			else
			{
				cout<<"\n----Enter Correct Time----\n";
			}
		}
		else if(type[j]=="bike" || type[j]=="Bike")
		{
			float tax=2.50;
			int entryh=convert24hours(entry_hour[j],entry_period[j]);
			int exith=convert24hours(exit_hour[j],exit_period[j]);
			//Hour Conversion to minutes
			int entry_total=entryh*60+entry_min[j];
			int exit_total=exith*60+exit_min[j];
			int duration=exit_total-entry_total;
			if(duration>0)
			{
				float charge_bike=duration*tax;
				cout<<"\nSlot #"<<slot_numbers[j]<<" Duartion is "<<duration<<" Minutes";
				cout<<"\nYou Have Been Charged="<<charge_bike<<"\n";
				total_tax+=charge_bike;
			}
			else
			{
				cout<<"\n----Enter Correct Time----\n";
			}
		}
		else if(type[j]=="truck" || type[j]=="Truck")
		{
			float tax=10;	
			int entryh=convert24hours(entry_hour[j],entry_period[j]);
			int exith=convert24hours(exit_hour[j],exit_period[j]);
			//Hour Conversion to Minutes
			int entry_total=entryh*60+entry_min[j];
			int exit_total=exith*60+exit_min[j];
			int duration=exit_total-entry_total;
			if(duration>0)
			{
				float charge_truck=duration*tax;
				cout<<"\nSlot #"<<slot_numbers[j]<<" Duartion is "<<duration<<" Minutes";
				cout<<"\nYou Have Been Charged="<<charge_truck<<"\n";
				total_tax+=charge_truck;
			}
			else
			{
				cout<<"\n----Enter Correct Time----\n";
			}
		}
		else if(type[j]=="bus" || type[j]=="Bus")
		{
			float tax=7;
			int entryh=convert24hours(entry_hour[j],entry_period[j]);
			int exith=convert24hours(exit_hour[j],exit_period[j]);
			//Hour Conversion to minutes
			int entry_total=entryh*60+entry_min[j];
			int exit_total=exith*60+exit_min[j];
			int duration=exit_total-entry_total;
			if(duration>0)
			{
				float charge_bus=duration*tax;
				cout<<"\nSlot #"<<slot_numbers[j]<<" Duartion is "<<duration<<" Minutes";
				cout<<"\nYou Have Been Charged="<<charge_bus<<"\n";
				total_tax+=charge_bus;
			}
			else
			{
				cout<<"\n----Enter Correct Time----\n";
			}
		}
		else if(type[j]=="van" || type[j]=="Van")
		{
			float tax=7.50;
			int entryh=convert24hours(entry_hour[j],entry_period[j]);
			int exith=convert24hours(exit_hour[j],exit_period[j]);
			//Hour Conversion to minutes
			int entry_total=entryh*60+entry_min[j];
			int exit_total=exith*60+exit_min[j];
			int duration=exit_total-entry_total;
			if(duration>0)
			{
				float charge_van=duration*tax;
				cout<<"\nSlot #"<<slot_numbers[j]<<" Duartion is "<<duration<<" Minutes";
				cout<<"\nYou Have Been Charged="<<charge_van<<"\n";
				total_tax+=charge_van;
			}
			else
			{
				cout<<"\n----Enter Correct Time----\n";
			}
	    }
    	else
	    {
		       cout<<"\n----Sorry, No Vehicle Has Been Found----\n";
	    }
   }
   cout<<"\nTotal Tax Collected "<<total_tax<<" PKR\n";
}
//Function to Update
void update()
{
	int slot;
	cout<<"\n-----Vehicle Updating System-----\n";
	cout<<"\nEnter Slot=";
	cin>>slot;
	for(int i=0;i<vehicle_count;i++)
	{
		if(slot==slot_numbers[i])
		{
			rap:
			int ch;
			cout<<"\n1:Number Plate\n";
			cout<<"\n2:Type of Vehicle\n";
			cout<<"\n3:Owner Name\n";
			cout<<"\n4:Exit Time\n";
			cout<<"\n5:Contact Number\n";
			cout<<"\n6:Vehicle Name and Model";
			cout<<"\nEnter your Option:";
			cin>>ch;
			switch(ch)
			{
				case 1:
					cout<<"\nEnter New Number Plate:";
					cin>>number_plate[i];
					break;
				case 2:
					cout<<"\nEnter New Type of Vehicle:";
					cin>>type[i];
					break;
				case 3:
					cout<<"\nEnter New Owner Name:";
					cin.ignore();
					getline(cin, owner_name[i]);
					break;
				case 4:
					cout<<"\nEnter New Exit Time(Hour, Minute, AM/PM):";
					cin>>exit_hour[i]>>exit_min[i]>>exit_period[i];
					break;
				case 5:
					cout<<"\nEnter New Contact Number=";
					cin.ignore();
					getline(cin, contact_number[i]);
					break;
				case 6:
					cout<<"\nEnter New Car Model and Name=";
					cin.ignore();
					getline(cin, vehicle_name[i]);
				default:
					cout<<"\n---Invalid Choice----\n";
					goto rap;
					break;
			}
			cout<<"\n-----Updated Vehicle Info-----\n";
			cout<<"\nNumber Plate:"<<number_plate[i]<<"\n";
			cout<<"\nType of Vehicle:"<<type[i]<<"\n";
			cout<<"\nOwner Name:"<<owner_name[i]<<"\n";
			cout<<"\nContact Number:"<<contact_number[i]<<"\n";
			cout<<"\nExit Time:"<<exit_hour[i]<<":"<<exit_min[i]<<" "<<exit_period[i];
			overwrite_file();
			return;
		}
		else
		{
			cout<<"\n----Not Found----\n";
			return;
		}
	}
}
//Main Menu Function
int main()
{
	load_data();
	bool check=true;
	while(check)
	{
	  //Main Menu
	  int opt;
	  cout<<"\n----------Parking Management System----------\n";
	  cout<<"\n1:Add Vehicle\n";
	  cout<<"\n2:Remove Vehicle\n";
	  cout<<"\n3:Show Parked Vehicles\n";
	  cout<<"\n4:Search Vehicle\n";
	  cout<<"\n5:Tax Calculator\n";
      cout<<"\n6:Update\n";
      cout<<"\n7:Exit\n";
	  cout<<"\nEnter Your Option 1-6:";
	  cin>>opt;
	  switch(opt)
	  {
		case 1:
			add_vehicle();
			break;
		case 2:
			remove_vehicle();
			break;
		case 3:
			show_parked_vehicle();
			break;
		case 4:
			search_vehicle();
			break;
		case 5:
			tax_calculator();
			break;
		case 6:
			update();
			break;
		case 7:
			check=false;
			overwrite_file();
			cout<<"\n----------Thank You!!----------\n";
			break;
		default:
			cout<<"\nEnter Valid Chooice 1-6!!\n";
			break;
	  }
	}
}