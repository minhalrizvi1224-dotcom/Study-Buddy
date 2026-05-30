//For input and output (stadard library).
#include <iostream>
//For an that can resize itself like vector (dynamic array).
#include <vector>
//For storing string values.
#include <string>
//For functions related to date and time (availability).
#include <ctime>
//For contain std algo's like sort(), find(), count(), etc.
#include <algorithm>
//For using general purpose functions: memory allocation, process control, conversions, random numbers rand().
#include <cstdlib>
//For using character handling functions like isdigit(), isalpha(), toupper(), etc.
#include <cctype>
//Offers modern random number generation utilities. 
#include <random>
//For timekeeping and duration measurement.
#include <chrono>
//Provides information about data type limits.
#include <limits>
//Supports regular expressions for pattern matching in strings using std::regex\.
#include <regex>

using namespace std;
//For key encryption at the time of signup.
const char ENCRYPTION_KEY = '#';
//strcut using for initialize diff datatypes in single fn.
struct User {
    string name, email, password, subject, availability, learningStyle;
    vector<string> history;
    int point = 0;
    bool isAdmin = false;
};
//For valid emails.
string getValidEmail(string prompt) {
    string email;
    regex pattern(R"(^[\w\.-]+@[\w\.-]+\.\w{2,}$)");
    while (true) {
        cout << prompt;
        getline(cin, email);
        if (regex_match(email, pattern)) {
            return email;
        } else {
            cout << "Invalid input. Please enter a valid email address.\n";
             getline(cin, email);
        }
    }
}
int getValidInt(string prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear(); // clear the error flag.
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Agar jaise koi bad input hoga tou usse hata dega.
            cout << "Invalid input. Please enter a valid number.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Extra input jo bhe hoga usse hata dega.
            return value;
        }
    }
}
//Admins accounts.
vector<User> users;
map<string, string> adminaccounts = {
    {"mi3ala@gmail.com", "Her-obsession"}
};
//Backup plan (it creates 6 digits numeric key validation code). 
// string generateVerificationCode() {
//     string code = "";
//     for (int i = 0; i < 6; ++i) {
//         code += '0' + rand() % 10;
//     }
//     return code;
// }
//It creates 8 alpha-numeric key validation code.
    string generateVerificationCode(int length = 8) {
    const std::string characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    string code;
    // Seed with high-resolution time for uniqueness.
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    std::mt19937 rng(seed);
    std::uniform_int_distribution<> dist(0, characters.size() - 1);
    for (int i = 0; i < length; ++i) {
        code += characters[dist(rng)];
    }
    return code;
}
bool emailExists(const string& email) {
    for (const auto& user : users) {
        if (user.email == email) {
            return true;
        }
    }
    return false;
}
//Function for giving points to other users. 
void givePoints(User* giver) {
    string recipientEmail;
    int points;
    if (giver->point < points) {
    cout << "You do not have enough points to give.\n";
    //return;
}
    cout << "\n--- Give Points ---\n";
    cout << "Enter the email of the user you want to give points to: ";
    getline(cin, recipientEmail);
    if (recipientEmail == giver->email) {
        cout << "You cannot give points to yourself!\n";
        return;
    }
    User* recipient = nullptr;
    for (auto& user : users) {
        if (user.email == recipientEmail) {
            recipient = &user;
            break;
        }
    }
    if (!recipient) {
        cout << "User not found.\n";
        return;
    }
    cout << "How many points would you like to give? ";
    cin >> points;
    cin.ignore();
    if (points <= 0) {
        cout << "Invalid amount.\n";
        return;
    }
    recipient->point += points;
    cout << "You gave " << points << " points to " << recipient->name << ".\n";
    giver->history.push_back("Gave " + to_string(points) + " points to " + recipient->name);
    recipient->history.push_back("Received " + to_string(points) + " points from " + giver->name);
}
//Function for edit profile feature which I added in the user's dashboard.
void editProfile(User* user) {
    cout << "\n--- Edit Profile ---\n";
    cout << "Current Subject: " << user->subject << "\n";
    cout << "Enter new subject (or press enter to keep current): ";
    string input;
    getline(cin, input);
    if (!input.empty()) user->subject = input;
    cout << "Current Availability: " << user->availability << "\n";
    cout << "Enter new availability (or press enter to keep current): ";
    getline(cin, input);
    if (!input.empty()) user->availability = input;

    cout << "Current Learning Style: " << user->learningStyle << "\n";
    cout << "Enter new learning style (or press enter to keep current): ";
    getline(cin, input);
    if (!input.empty()) user->learningStyle = input;

    cout << "Profile updated!\n";
}
//Funtion for password creation for users.
string xorEncryptDecrypt(const string &text) {
    string result;
    for (char c : text) {
        result += c ^ ENCRYPTION_KEY;
    }
    return result;
}
//Funtion for find perfect matchStudyPartner.
void matchStudyPartner(User* currentUser) {
    cout << "\n--- Finding a Study Partner ---\n";
    User* bestMatch = nullptr;
    int highestMatchScore = 0;

    for (auto& user : users) {
        if (user.email == currentUser->email || user.isAdmin) continue;

        int matchScore = 0;

        if (user.subject == currentUser->subject) matchScore++;
        if (user.availability == currentUser->availability) matchScore++;
        if (user.learningStyle == currentUser->learningStyle) matchScore++;

        if (matchScore > highestMatchScore) {
            highestMatchScore = matchScore;
            bestMatch = &user;
        }

        if (matchScore == 3) break;  // perfect match found
    }
    if (bestMatch && highestMatchScore >= 2) {
       cout << "[✔] Matched with: "<< bestMatch->name << " (" << bestMatch->email << ")\n";
        string matchRecord = "Matched with: " + bestMatch->name + " (" + bestMatch->email + ")";
        currentUser->history.push_back(matchRecord);
        bestMatch->history.push_back("Matched with: " + currentUser->name + " (" + currentUser->email + ")");
    } else {
       cout << "[✘] No suitable study partner found at the moment.\n";
    }
}
void preloadUsers() {
    //admin # 01:
    users.push_back({"Minhal", "mi3ala@gmail.com", "Her-obsession", "Mess", "Night", "Rough", {}, true});
    /*All users info*/
    //user # 01:
    users.push_back({"Omaima Zahid", "omaimazahid14@gmail.com", xorEncryptDecrypt("!@#$%^&*2501"), "Functional English", "Morning", "Visual", {}, 0, false});
    //user # 02:
    users.push_back({"Muhammad Aqdas", "can'tgive@gmail.com", xorEncryptDecrypt("!@#$%^&*2502"), "Computer Programming", "Morning", "Visual, Auditory", {}, 0, false});
    //user # 03:
    users.push_back({"Bilal Ahmed Ansari", "bilalahmedansarii786@gmail.com", xorEncryptDecrypt("!@#$%^&*2503"), "Calculus", "Night", "Visual", {}, 0, false});
    //user # 04:
    users.push_back({"Taha Shafiq", "tahak21855@gmail.com", xorEncryptDecrypt("!@#$%^&*2504"), "Computer Programming", "Evening", "Auditory", {}, 0, false});
    //user # 05:
    users.push_back({"Usman Ghani", "usmannasir3737@gmail.com", xorEncryptDecrypt("!@#$%^&*2505"), "Computer Programming", "Night", "Visual", {}, 0, false});
    //user # 06:
    users.push_back({"Hafiz Muhammad Waleed", "waleedmadni90909@gmail.com", xorEncryptDecrypt("!@#$%^&*2506"), "Calculus", "Evening", "Visual", {}, 0, false});
    //user # 07:
    users.push_back({"Laiba saleem", "laibazamda000@gmail.com", xorEncryptDecrypt("!@#$%^&*2507"), "AICT", "Morning", "Visual", {}, 0, false});
    //user # 08:
    users.push_back({"Hamdan John", "SP25BSSE0063@maju.edu.pk", xorEncryptDecrypt("!@#$%^&*2508"), "Calculus", "Evening", "Auditory", {}, 0, false});
    //user # 09:
    users.push_back({"Muhammad Hassan", "hassanyousuf206@gmail.com", xorEncryptDecrypt("!@#$%^&*2509"), "AICT", "Morning", "Visual, Auditory", {}, 0, false});
    //user # 10:
    users.push_back({"Maryam Khan", "maryamk1232006@gmail.com", xorEncryptDecrypt("!@#$%^&*2510"), "AICT", "Evening", "Visual", {}, 0, false});
    //user # 11:
    users.push_back({"Hassan Khaleel", "hk450408@gmail.com", xorEncryptDecrypt("!@#$%^&*2511"), "Computer Programming", "Night", "Visual, Auditory", {}, 0, false});
    //user # 12:
    users.push_back({"Amna Irfan", "amnairfan90@gmail.com", xorEncryptDecrypt("!@#$%^&*2512"), "AICT", "Evening", "Auditory", {}, 0, false});
    //user # 13:
    users.push_back({"Noman Siddique", "Nomannsiddique@gmail.com", xorEncryptDecrypt("!@#$%^&*2513"), "Computer Programming", "Night", "Visual", {}, 0, false});
    //user # 14:
    users.push_back({"Syeda Aliza Zehra", "alizazehra513@gmail.com", xorEncryptDecrypt("!@#$%^&*2514"), "AICT", "Night", "Visual", {}, 0, false});
    //user # 15:
    users.push_back({"Fatima Hafeez", "fatimahafeez776@gmail.com", xorEncryptDecrypt("!@#$%^&*2515"), "AICT", "Night", "Auditory", {}, 0, false});
    //user # 16:
    users.push_back({"Rushna Yousuf", "rushnayousuf1@gmail.com", xorEncryptDecrypt("!@#$%^&*2516"), "AICT", "Morning", "Visual", {}, 0, false});
    //user # 17:
    users.push_back({"Faraz Ahmed", "fa3615770@gmail.com", xorEncryptDecrypt("!@#$%^&*2517"), "AICT", "Morning", "Visual", {}, 0, false});
    //user # 18:
    users.push_back({"Hamna Iraj Haqqi", "hamnairaj29@gmail.com", xorEncryptDecrypt("!@#$%^&*2518"), "Calculus", "Night", "Visual", {}, 0, false});
    //user # 19:
    users.push_back({"Shamal", "shamalmushtaq@gmail.com", xorEncryptDecrypt("!@#$%^&*2519"), "AICT", "Morning", "Visual", {}, 0, false});
    //user # 20:
    users.push_back({"Areej Shaikh", "areeh.shaikh14@gmail.com", xorEncryptDecrypt("!@#$%^&*2520"), "AICT, Fnctional English", "Evening", "Visual", {}, 0, false});
}
//The main (sign-up)...
void signUp() {
    //If the user's age is "<18" then user is not eligible for this.(Q k school colleges mein group study ki need nhe hoti in mah opinion).
    int age = getValidInt("Enter your age: ");
    cout << "You entered: "<<age<< endl;
        if(age < 18 || age >40){
            cout<< "You are not eligible for this:"<<endl;
       exit(0);     
        }
    cout << "You are eligible. Proceeding..." << endl;
    User newUser;
    cout << "\n--- Sign Up ---\n";
    cout << "Enter your name: ";
    cin.ignore(); // ignore leftover newline
    getline(cin, newUser.name);
    cout << "Enter your email: ";
    getline(cin, newUser.email);
    if (emailExists(newUser.email)) {
        cout << "Email already registered. Try logging in.\n";
        string retryEmail = getValidEmail("Enter a different email: ");
        newUser.email = retryEmail; // use the new email
    }
    // Email verification step
    string code = generateVerificationCode(); // Generate 8-character code (main)
    cout << "Verification code sent to email (simulated): " << code << endl;
    string enteredCode;
    cout << "Enter the verification code: ";
    getline(cin, enteredCode);

    if (enteredCode != code) {
        cout << "Verification failed. Signup aborted.\n";
        return;
    }
    cout << "Enter a password: ";
    getline(cin, newUser.password);
    newUser.password = xorEncryptDecrypt(newUser.password); // Encrypt password
    cout << "Enter subject: ";
    getline(cin, newUser.subject);
    cout << "Enter availability (Morning/Evening/Night): ";
    getline(cin, newUser.availability);
    cout << "Enter learning style (Visual, Auditory, etc.): ";
    getline(cin, newUser.learningStyle);
    newUser.isAdmin = adminaccounts.find(newUser.email) != adminaccounts.end();
    users.push_back(newUser);
    cout << "Account created successfully! Please log in.\n";
}
//Login feature for the user's who are already register or new sign-up.
User* loginUser() {
    string email, password;
    cout << "\n--- User Login ---\n";
    cout << "Email: ";
    getline(cin, email);
    cout << "Password: ";
    getline(cin, password);
    for (auto& user : users) {
        if (user.email == email && xorEncryptDecrypt(user.password) == password && !user.isAdmin) {
            cout << "Welcome back, " << user.name << "!\n";
            return &user;
        }
    }
    cout << "Invalid user login.\n";
    return nullptr;
}
    void aboutUs(){
    cout<<"*Welcome to Study Buddy Matchmaker*\n";
    cout<<"It is a console-based application designed to help students connect with ideal study partners,stay motivated, and enhance their academic performance through gamified learning. This project was developed with the goal of promotion collaborative study habits and reducing the isolation often faced by students during academic preparation. Users can register, find study buddies based on preferences, and earn points through engagement. These points can be exchanged or   tracked to encourage consistent participation.\n";
}
    void keyfeatures(){
  cout<<"____________:KEY FEATURES INCLUDE:_____________\n";
  cout<<"User registration and login\n";
  cout<<"Study partner matching\n";
  cout<<"Point-based reward system\n";
  cout<<"Admin dashboard with analytics\n";
  cout<<"Email verification with encryption\n";
  cout<<"Profile management\n";
  cout<<"Gamified experience with history tracking\n";
  cout<<"This app is written in C++, showcasing how console applications can be both functional and interactive. We believe that studying is better together. With this tool, we hope to make collaborative learning accessible, fun, and rewarding for everyone.\n";
}
//User dashboard.
void userDashboard(User* user) {
    int choice;
    do {
        cout << "\n--- User Dashboard ---\n";
        cout << "1. View History\n";
        cout << "2. Clear History\n";
        cout << "3. Find Study Partner\n";
        cout << "4. Give Points\n";
        cout << "5. Edit Profile\n";
        cout << "6. Logout\n";
        cout << "Enter choice: ";
        string input;
        getline(cin, input);
        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        switch (choice) {
            case 1:
                cout << "\n--- Your History ---\n";
                if (user->history.empty()) {
                    cout << "No history available.\n";
                } else {
                    for (const auto& entry : user->history) {
                        cout << entry << endl;
                    }
                }
                break;
            case 2:
                user->history.clear();
                cout << "History cleared.\n";
                break;
            case 3:
                matchStudyPartner(user);
                break;
            case 4:
                givePoints(user);
                break;
            case 5:
                editProfile(user);
                break;
            case 6:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid option.\n";
                break;
        }
    } while (choice != 6);
}
//Admin dashboard.
void adminDashboard(const string& adminEmail) {
    int choice;
    do {
        cout << "\n--- Admin Dashboard ---\n";
        cout << "1. View All Users\n";
        cout << "2. Delete User\n";
        cout << "3. View My Study Partner\n";
        cout << "4. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();
        if (choice == 1) {
            cout << "\n--- All Registered Users ---\n";
            for (const auto& user : users) {
                cout << "Name: " << user.name << ", Email: " << user.email
                     << (user.isAdmin ? " (Admin)" : "") << endl;
            }
        } else if (choice == 2) {
            string email;
            cout << "Enter email of the user to delete: ";
            getline(cin, email);
            if (adminaccounts.count(email)) {
                cout << "Cannot delete another admin account.\n";
                continue;
            }
            auto it = remove_if(users.begin(), users.end(), [&](const User& u) {
                return u.email == email;
            });
            if (it != users.end()) {
                users.erase(it, users.end());
                cout << "User deleted.\n";
            } else {
                cout << "User not found.\n";
            }
        } else if (choice == 3) {
            cout << "\n--- Your Study Partner ---\n";
            cout << "No study partner assigned.\n";
        } else if (choice == 4) {
            cout << "Logging out...\n";
        } else {
            cout << "Invalid option.\n";
        }
    } while (choice != 4);
if (choice == 5) {
    cout << "\n--- Total Points of All Users ---\n";
    for (const auto& user : users) {
        if (!user.isAdmin) {
            cout << user.name << " (" << user.email << ") - Points: " << user.point << endl;
        }
    }
}

}
//Admin login.
bool adminLogin() {
    string email, password;
    cout << "\n--- Admin Login ---\n";
    cout << "Admin Email: ";
    getline(cin, email);
    cout << "Password: ";
    getline(cin, password);
    auto it = adminaccounts.find(email);
    if (it != adminaccounts.end() && it->second == password) {
        cout << "Admin login successful. Welcome, Admin!\n";
        adminDashboard(email);
        return true;
    }
    cout << "Invalid admin credentials.\n";
    return false;
}
//Calling the main fn.
int main() {
    //Kuch khaas nhe but imp hai... saare fn jo upper banaye hein usse call karaya hai bas.
    preloadUsers();
    int choice;
    do {
        cout << "\n--- Welcome to Study Buddy ---\n";
        cout << "1. Sign Up\n";
        cout << "2. User Login\n";
        cout << "3. Admin Login\n";
        cout << "4. About Us\n";
        cout << "5. Key Features\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();
        if (choice == 1) {
            signUp();
        } else if (choice == 2) {
            User* user = loginUser();
            if (user) {
                userDashboard(user);
            }
        } else if (choice == 3) {
            adminLogin();
        }else if (choice == 4){
            aboutUs();
        }else if (choice ==5){
            keyfeatures();
        } else if (choice != 6) {
            cout << "Invalid option.\n";
        }
    } while (choice != 6);
    cout << "Goodbye!\n";
    return 0;
}