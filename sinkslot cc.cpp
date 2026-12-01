#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <iomanip>

using namespace std;

// ==========================================
// 1. Constants & Formatting Helpers
// ==========================================
const vector<int> HOURS = {8, 9, 10, 12, 14, 16, 17, 18, 19, 20};
const vector<string> STAGES = {
    "Order placed", "Packed", "Shipped", "Out for delivery", "Delivered"
};

string formatHour(int h) {
    int h12 = h % 12;
    if (h12 == 0) h12 = 12;
    return to_string(h12) + (h < 12 ? " AM" : " PM");
}

string formatSlot(int h) {
    return formatHour(h) + "-" + formatHour(h + 1);
}

string formatDate(int day) {
    if (day > 0) return "December " + to_string(day);
    return "November " + to_string(31 + day);
}

// Day of week for December 2026 (Dec 1, 2026 is Tuesday = 2)
// 0 = Sun, 1 = Mon, ..., 6 = Sat
int getDayOfWeek(int day) {
    return (2 + (day - 1)) % 7;
}

// ==========================================
// 2. Data Structures
// ==========================================
struct Order {
    string id;
    string item;
    string source;
    string partner;
    string location;
    int day;
    int earliestDay;
    int hour; // -1 means no slot chosen yet
    int stage;
    bool missed = false;
    bool delayed = false;
};

struct Notification {
    string title;
    string message;
};

struct OneTimeAvail {
    bool active = false;
    int day = 0;
    int startHour = 0;
    int endHour = 0;
};

// ==========================================
// 3. SlotSync Engine Class
// ==========================================
class SlotSyncApp {
private:
    bool away = false;
    int avoidedCount = 6;
    vector<Order> orders;
    vector<Notification> notifications;
    map<string, int> bookings; // key: "day|hour" -> count
    map<int, int> history;     // key: hour -> count

    // Weekly availability preferences [startHour, endHour]
    pair<int, int> wkPref = {19, 21};
    pair<int, int> satPref = {10, 17};
    pair<int, int> sunPref = {8, 21};
    OneTimeAvail oncePref;

public:
    SlotSyncApp() {
        history[19] = 4;
        history[20] = 2;
        history[18] = 1;

        orders = {
            {"SS-1042", "Wireless Earbuds", "Demo Store", "Ravi K. - QuickShip", "Block A, Demo Residency", 3, 3, -1, 2, false, false},
            {"SS-1047", "Running Shoes", "Demo Fashion", "Anita S. - SwiftCourier", "Block A, Demo Residency", 4, 4, -1, 2, false, false},
            {"SS-1038", "Desk Lamp", "Demo Home", "Ravi K. - QuickShip", "Block A, Demo Residency", 1, 1, 18, 3, false, false},
            {"SS-1021", "Notebook Set", "Demo Books", "Anita S. - SwiftCourier", "Block A, Demo Residency", -3, -3, 19, 4, false, false},
            {"SS-1015", "Phone Case", "Demo Store", "Ravi K. - QuickShip", "Block A, Demo Residency", -6, -6, 11, 4, true, false}
        };

        addNotification("Upcoming delivery", "Your Wireless Earbuds (SS-1042) arrive on December 3. Choose a time that suits you.");
    }

    void addNotification(const string& title, const string& msg) {
        notifications.insert(notifications.begin(), {title, msg});
    }

    // Slot status: returns "open", "booked", or "unavail", and sets slotsLeft
    string getSlotStatus(int day, int h, int& slotsLeft) {
        slotsLeft = 0;
        if (day < 2 && day != 1) return "unavail";
        if (day == 1 && h <= 15) return "unavail";

        int seed = (day == 3 && h == 19) ? 4 : (day * 7 + h * 3) % 10;
        if (seed < 2) return "unavail";

        string key = to_string(day) + "|" + to_string(h);
        int used = (seed % 4) + bookings[key];
        if (used >= 3) return "booked";

        slotsLeft = 3 - used;
        return "open";
    }

    bool fitsPreference(int day, int h) {
        if (away) return false;
        if (oncePref.active && oncePref.day == day) {
            return h >= oncePref.startHour && (h + 1) <= oncePref.endHour;
        }
        int dow = getDayOfWeek(day);
        pair<int, int> p = (dow == 0) ? sunPref : (dow == 6 ? satPref : wkPref);
        return h >= p.first && (h + 1) <= p.second;
    }

    string getStatusBadge(const Order& o) {
        if (o.missed) return "[MISSED]";
        if (o.stage == 4) return "[DELIVERED]";
        if (o.delayed) return "[DELAYED]";
        return "[" + STAGES[o.stage] + "]";
    }

    string getSlotText(const Order& o) {
        if (o.hour == -1) return "No slot chosen yet";
        return formatDate(o.day) + ", " + formatSlot(o.hour);
    }

    // ==========================================
    // Customer Features
    // ==========================================
    void viewDashboard() {
        int completed = 0;
        for (const auto& o : orders) {
            if (o.stage == 4 && !o.missed) completed++;
        }

        int topHour = -1, maxCount = -1;
        for (const auto& kv : history) {
            if (kv.second > maxCount) {
                maxCount = kv.second;
                topHour = kv.first;
            }
        }

        cout << "\n================ CUSTOMER DASHBOARD ================\n";
        cout << "Delivered on time: " << (completed + avoidedCount)
             << " | Missed avoided: " << avoidedCount
             << " | Time saved: " << (avoidedCount * 45 + completed * 20) << " min\n";
        cout << "Usual time (Memory): " << (topHour != -1 ? formatSlot(topHour) : "None")
             << " | Status: " << (away ? "UNAVAILABLE (Away)" : "AVAILABLE") << "\n";
        cout << "----------------------------------------------------\n";

        for (const auto& o : orders) {
            cout << o.id << " | " << left << setw(18) << o.item << " | " << getStatusBadge(o) << "\n";
            cout << "   Expected: " << (o.day > 0 ? formatDate(o.day) : "Delivered")
                 << " | Slot: " << getSlotText(o) << "\n";
            if (o.delayed) {
                cout << "   [!] Delay Assistant: Agent reported a delay. Try 7 PM-8 PM or 8 PM-9 PM tomorrow.\n";
            }
        }
    }

    void scheduleDelivery() {
        cout << "\n================ SCHEDULE DELIVERY =================\n";
        vector<int> eligibleIndices;
        for (size_t i = 0; i < orders.size(); i++) {
            if (orders[i].stage < 3 && !orders[i].missed) {
                eligibleIndices.push_back(i);
                cout << eligibleIndices.size() << ". " << orders[i].id << " - " << orders[i].item
                     << " (Earliest: " << formatDate(orders[i].earliestDay)
                     << ", Current: " << getSlotText(orders[i]) << ")\n";
            }
        }

        if (eligibleIndices.empty()) {
            cout << "No eligible orders available to schedule.\n";
            return;
        }

        cout << "Enter order number to schedule (1-" << eligibleIndices.size() << "): ";
        int choice;
        cin >> choice;
        if (choice < 1 || choice > (int)eligibleIndices.size()) {
            cout << "Invalid selection.\n";
            return;
        }

        Order& target = orders[eligibleIndices[choice - 1]];

        // Show recommended slots
        cout << "\nRecommended slots matching your availability:\n";
        int recCount = 0;
        for (int d = target.earliestDay; d <= 8 && recCount < 3; d++) {
            for (int h : HOURS) {
                int left = 0;
                if (recCount < 3 && getSlotStatus(d, h, left) == "open" && fitsPreference(d, h)) {
                    cout << "  * " << formatDate(d) << " | " << formatSlot(h) << " (" << left << " left)\n";
                    recCount++;
                }
            }
        }
        if (recCount == 0) cout << "  (None - marked away or no matching slots)\n";

        cout << "\nPick a day in December 2026 (" << target.earliestDay << " to 14): ";
        int day;
        cin >> day;
        if (day < target.earliestDay || day > 14) {
            cout << "Invalid day. Must be between " << target.earliestDay << " and 14.\n";
            return;
        }

        cout << "\nAvailable time windows for " << formatDate(day) << ":\n";
        for (size_t i = 0; i < HOURS.size(); i++) {
            int h = HOURS[i];
            int left = 0;
            string status = getSlotStatus(day, h, left);
            cout << setw(2) << (i + 1) << ". " << setw(12) << formatSlot(h) << " -> ";
            if (status == "open") {
                cout << "OPEN (" << left << " left)" << (fitsPreference(day, h) ? " [Matches Availability]" : "") << "\n";
            } else if (status == "booked") {
                cout << "FULLY BOOKED\n";
            } else {
                cout << "UNAVAILABLE\n";
            }
        }

        cout << "Select time slot (1-" << HOURS.size() << "): ";
        int slotIdx;
        cin >> slotIdx;
        if (slotIdx < 1 || slotIdx > (int)HOURS.size()) {
            cout << "Invalid slot.\n";
            return;
        }

        int chosenHour = HOURS[slotIdx - 1];
        int left = 0;
        if (getSlotStatus(day, chosenHour, left) != "open" || left < 1) {
            cout << "Selected slot is not available.\n";
            return;
        }

        cin.ignore();
        cout << "Backup receiver name & phone (optional, press Enter to skip): ";
        string backup;
        getline(cin, backup);

        // Release old booking if rescheduling
        bool wasScheduled = (target.hour != -1);
        if (wasScheduled) {
            bookings[to_string(target.day) + "|" + to_string(target.hour)]--;
        }

        target.day = day;
        target.hour = chosenHour;
        target.delayed = false;
        bookings[to_string(day) + "|" + to_string(chosenHour)]++;
        history[chosenHour]++;
        avoidedCount++;

        string msg = "Delivery for " + target.id + " scheduled on " + formatDate(day) + ", " + formatSlot(chosenHour) + ".";
        if (!backup.empty()) msg += " Backup receiver: " + backup + ".";

        addNotification(wasScheduled ? "Delivery rescheduled" : "Slot confirmed", msg);
        cout << "\n[SUCCESS] " << msg << "\n";
        cout << "[Simulated SMS & Email sent to customer and delivery agent]\n";
    }

    void trackOrder() {
        cout << "\n================== TRACK ORDER =====================\n";
        for (size_t i = 0; i < orders.size(); i++) {
            cout << (i + 1) << ". " << orders[i].id << " - " << orders[i].item << " " << getStatusBadge(orders[i]) << "\n";
        }
        cout << "Select order to track (1-" << orders.size() << "): ";
        int idx;
        cin >> idx;
        if (idx < 1 || idx > (int)orders.size()) return;

        Order& o = orders[idx - 1];
        cout << "\nTracking " << o.item << " (" << o.id << ") | Partner: " << o.partner << "\n";
        cout << "Scheduled Slot: " << getSlotText(o) << "\n\n";
        for (int i = 0; i < (int)STAGES.size(); i++) {
            string marker = (i < o.stage || o.stage == 4) ? "[?]" : (i == o.stage ? "[>]" : "[ ]");
            cout << "  " << marker << " " << STAGES[i];
            if (i == 3 && o.hour != -1) cout << " (Window: " << formatSlot(o.hour) << ")";
            cout << "\n";
        }

        if (o.stage < 4 && !o.missed) {
            cout << "\nSimulate next courier update? (1 = Yes, 0 = No): ";
            int sim;
            cin >> sim;
            if (sim == 1) {
                o.stage++;
                if (o.stage == 3) addNotification("Agent approaching", "Your agent is nearing for " + o.item + " (" + o.id + ").");
                if (o.stage == 4) addNotification("Successfully delivered", o.item + " (" + o.id + ") was delivered.");
                cout << "Updated stage to: " << STAGES[o.stage] << "\n";
            }
        }
    }

    void manageAvailability() {
        cout << "\n=============== AVAILABILITY SETTINGS ==============\n";
        cout << "1. Toggle Quick Away Mode (Currently: " << (away ? "AWAY" : "AVAILABLE") << ")\n";
        cout << "2. Set Weekly Weekday Hours (Currently: " << formatHour(wkPref.first) << " - " << formatHour(wkPref.second) << ")\n";
        cout << "3. Set One-Time Availability\n";
        cout << "Choose option: ";
        int opt;
        cin >> opt;

        if (opt == 1) {
            away = !away;
            addNotification("Availability updated", away ? "Marked unavailable. Recommendations paused." : "Marked available.");
            cout << "Status updated to: " << (away ? "AWAY" : "AVAILABLE") << "\n";
        } else if (opt == 2) {
            cout << "Enter start hour (0-23) and end hour (1-24): ";
            cin >> wkPref.first >> wkPref.second;
            cout << "Weekday availability updated.\n";
        } else if (opt == 3) {
            cout << "Enter December day (2-14), start hour, and end hour: ";
            cin >> oncePref.day >> oncePref.startHour >> oncePref.endHour;
            oncePref.active = true;
            addNotification("One-time availability set", "Home on " + formatDate(oncePref.day) + ", " + formatHour(oncePref.startHour) + " to " + formatHour(oncePref.endHour) + ".");
            cout << "One-time availability saved.\n";
        }
    }

    void viewNotifications() {
        cout << "\n=============== NOTIFICATION CENTRE ================\n";
        if (notifications.empty()) {
            cout << "No notifications yet.\n";
            return;
        }
        for (const auto& n : notifications) {
            cout << "* " << n.title << ": " << n.message << " [In-app | SMS | Email]\n";
        }
    }

    // ==========================================
    // Delivery Agent Features
    // ==========================================
    void agentMenu() {
        while (true) {
            cout << "\n============= DELIVERY AGENT DASHBOARD =============\n";
            vector<int> activeIdx;
            for (size_t i = 0; i < orders.size(); i++) {
                if (orders[i].stage < 4 && !orders[i].missed) {
                    activeIdx.push_back(i);
                    cout << activeIdx.size() << ". " << orders[i].id << " | " << orders[i].item
                         << " | " << getStatusBadge(orders[i]) << "\n"
                         << "   Loc: " << orders[i].location << " | Slot: " << getSlotText(orders[i]) << "\n";
                }
            }

            cout << "\nActions:\n";
            cout << "1. Mark order 'Out for delivery' (locks customer rescheduling)\n";
            cout << "2. Report delay (triggers Delay Assistant)\n";
            cout << "3. Mark order 'Delivered'\n";
            cout << "4. View chronological Route Plan\n";
            cout << "0. Switch back to Customer Mode\n";
            cout << "Select action: ";
            int act;
            cin >> act;

            if (act == 0) break;
            if (act == 4) {
                viewRoutePlan();
                continue;
            }

            if (activeIdx.empty()) {
                cout << "No active orders.\n";
                continue;
            }

            cout << "Select order number (1-" << activeIdx.size() << "): ";
            int oChoice;
            cin >> oChoice;
            if (oChoice < 1 || oChoice > (int)activeIdx.size()) continue;

            Order& target = orders[activeIdx[oChoice - 1]];
            if (act == 1 && target.stage < 3) {
                target.stage = 3;
                addNotification("Out for delivery", target.id + " is out for delivery. Reschedule is now locked.");
                cout << target.id << " marked Out for delivery.\n";
            } else if (act == 2) {
                target.delayed = true;
                addNotification("Unexpected delay", "Your delivery " + target.id + " is running late. See new slot suggestions.");
                cout << "Delay reported for " << target.id << ".\n";
            } else if (act == 3 && target.stage >= 3) {
                target.stage = 4;
                addNotification("Successfully delivered", target.item + " (" + target.id + ") was delivered.");
                cout << target.id << " marked Delivered.\n";
            } else {
                cout << "Action invalid for current order stage.\n";
            }
        }
    }

    void viewRoutePlan() {
        cout << "\n=================== ROUTE PLAN =====================\n";
        vector<Order> scheduled;
        for (const auto& o : orders) {
            if (o.stage < 4 && !o.missed && o.hour != -1) {
                scheduled.push_back(o);
            }
        }

        sort(scheduled.begin(), scheduled.end(), [](const Order& a, const Order& b) {
            if (a.day != b.day) return a.day < b.day;
            return a.hour < b.hour;
        });

        if (scheduled.empty()) {
            cout << "No scheduled stops yet.\n";
            return;
        }

        for (size_t i = 0; i < scheduled.size(); i++) {
            cout << "Stop " << (i + 1) << " | " << getSlotText(scheduled[i])
                 << " -> " << scheduled[i].item << " (" << scheduled[i].id << ") at " << scheduled[i].location << "\n";
        }
    }

    // ==========================================
    // Main Application Loop
    // ==========================================
    void run() {
        while (true) {
            cout << "\n====================================================\n";
            cout << "  SlotSync - Your Delivery, Your Schedule (Customer)
