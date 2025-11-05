🏠 Real Estate Management System (C++)  
Overview  
The Real Estate Management System (REMS) is a C++ application developed using Advanced Object-Oriented Programming (AOOP) concepts. It provides a simple and efficient way to manage real estate properties and user profiles. The system supports both Agents and Customers, each with unique permissions, and uses text files for data persistence — ensuring that all changes are automatically saved.  
  
💡 Key Features  
🔐 User Authentication – Users can register and log in as either an Agent or a Customer.  
🏘️ Property Management – Agents can add, edit, and delete property listings.  
👀 Property Viewing – Customers can browse available properties and view property details.  
🧾 Profile Management – Both Agents and Customers can manage their personal profiles.  
💾 Persistent Storage – All data (users and properties) are saved to .txt files for simplicity and portability.  
⚙️ Auto Property ID System – Property IDs are automatically generated and managed.  
   
🧱 Technologies Used  
Language: C++  
Concepts: Advanced OOP (Classes, Inheritance, File I/O, Exception Handling, Static Members)  
Storage: Plain text files (users.txt, properties.txt)  
  
🧮 Files Included  
REMS.cpp – Main source file containing the full implementation.  
REMS.exe – Compiled executable.  
users.txt – Stores registered users and their details.  
properties.txt – Stores property information and reservation status.  
  
🚀 How to Run  
Clone the repository:  
git clone https://github.com/bstanton83/Real-Estate-Management.git  
cd Real-Estate-Management  
Compile the program:  
g++ REMS.cpp -o REMS  
Run the executable:  
./REMS  
   
🧭 Future Improvements  
Implement data encryption for passwords.  
Add sorting and filtering features for property searches.  
Introduce a GUI version for improved user interaction. 
  
👤 Author  
Blake Stanton  
📍 Developed as part of an Advanced Object-Oriented Programming course project.  
💼 Designed to demonstrate strong understanding of file-based data management, user authentication, and modular C++ programming.  
