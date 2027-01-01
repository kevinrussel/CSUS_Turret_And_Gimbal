#include <iostream>
#include <string>
#include <vector>
int main() {
 std::vector<std::string> events;
    events.push_back("INFO Session started");
    events.push_back("WARNING Slow response");
    events.push_back("ERROR Sample file missing");
    events.push_back("INFO Session finished");
    events.push_back("Femi's ERROR");
 for (const auto& event : events) {
        std::cout << event << '\n';
 }
 std::cout << "Saved events: " << events.size() << '\n';
}
