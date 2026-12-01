<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0" />
  <title>TimeMyDrop — Choose Your Exact Delivery Time</title>
  <style>
    :root {
      --bg: #f4f7fb;
      --surface: #ffffff;
      --primary: #2563eb;
      --primary-hover: #1d4ed8;
      --primary-light: #eff6ff;
      --text-main: #0f172a;
      --text-muted: #64748b;
      --border: #e2e8f0;
      --success: #16a34a;
      --success-bg: #dcfce7;
      --warning: #d97706;
      --warning-bg: #fef3c7;
      --radius: 14px;
      --shadow: 0 4px 20px rgba(15, 23, 42, 0.06);
    }

    * {
      box-sizing: border-box;
      margin: 0;
      padding: 0;
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
    }

    body {
      background-color: var(--bg);
      color: var(--text-main);
      line-height: 1.5;
      padding-bottom: 60px;
    }

    header {
      background: var(--surface);
      border-bottom: 1px solid var(--border);
      position: sticky;
      top: 0;
      z-index: 20;
    }

    .nav-container {
      max-width: 960px;
      margin: 0 auto;
      padding: 14px 20px;
      display: flex;
      justify-content: space-between;
      align-items: center;
      gap: 12px;
      flex-wrap: wrap;
    }

    .brand {
      display: flex;
      align-items: center;
      gap: 10px;
      font-weight: 800;
      font-size: 1.25rem;
      color: var(--primary);
    }

    .brand-icon {
      background: var(--primary);
      color: white;
      width: 36px;
      height: 36px;
      border-radius: 10px;
      display: grid;
      place-items: center;
      font-size: 1.1rem;
    }

    .header-actions {
      display: flex;
      align-items: center;
      gap: 10px;
      flex-wrap: wrap;
    }

    .btn {
      border: none;
      border-radius: 10px;
      padding: 10px 16px;
      font-size: 0.9rem;
      font-weight: 600;
      cursor: pointer;
      transition: all 0.2s ease;
      display: inline-flex;
      align-items: center;
      gap: 6px;
    }

    .btn-primary {
      background: var(--primary);
      color: white;
    }

    .btn-primary:hover {
      background: var(--primary-hover);
      transform: translateY(-1px);
    }

    .btn-outline {
      background: var(--surface);
      color: var(--text-main);
      border: 1px solid var(--border);
    }

    .btn-outline:hover {
      background: var(--bg);
    }

    .btn-sm {
      padding: 7px 12px;
      font-size: 0.82rem;
    }

    main {
      max-width: 960px;
      margin: 24px auto;
      padding: 0 20px;
    }

    .sms-banner {
      background: linear-gradient(135deg, #1e293b, #0f172a);
      color: white;
      border-radius: var(--radius);
      padding: 18px 22px;
      margin-bottom: 24px;
      display: flex;
      justify-content: space-between;
      align-items: center;
      gap: 16px;
      flex-wrap: wrap;
      box-shadow: var(--shadow);
    }

    .sms-content {
      display: flex;
      align-items: flex-start;
      gap: 14px;
    }

    .sms-badge {
      background: rgba(59, 130, 246, 0.25);
      color: #93c5fd;
      font-size: 0.75rem;
      font-weight: 700;
      padding: 4px 10px;
      border-radius: 999px;
      text-transform: uppercase;
      letter-spacing: 0.5px;
      display: inline-block;
      margin-bottom: 6px;
    }

    .sms-text h3 {
      font-size: 1rem;
      font-weight: 600;
      margin-bottom: 4px;
    }

    .sms-text p {
      font-size: 0.88rem;
      color: #cbd5e1;
    }

    .top-grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
      gap: 16px;
      margin-bottom: 24px;
    }

    .stat-card {
      background: var(--surface);
      border: 1px solid var(--border);
      border-radius: var(--radius);
      padding: 18px;
      box-shadow: var(--shadow);
    }

    .stat-label {
      font-size: 0.82rem;
      color: var(--text-muted);
      font-weight: 600;
      margin-bottom: 6px;
    }

    .stat-value {
      font-size: 1.5rem;
      font-weight: 800;
      color: var(--text-main);
    }

    .stat-sub {
      font-size: 0.8rem;
      color: var(--text-muted);
      margin-top: 4px;
    }

    .section-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 16px;
      flex-wrap: wrap;
      gap: 12px;
    }

    .section-title {
      font-size: 1.2rem;
      font-weight: 700;
    }

    .tabs {
      display: flex;
      gap: 8px;
      background: var(--surface);
      padding: 4px;
      border-radius: 10px;
      border: 1px solid var(--border);
    }

    .tab {
      border: none;
      background: transparent;
      padding: 7px 14px;
      border-radius: 8px;
      font-size: 0.85rem;
      font-weight: 600;
      color: var(--text-muted);
      cursor: pointer;
    }

    .tab.active {
      background: var(--primary);
      color: white;
    }

    .orders-list {
      display: flex;
      flex-direction: column;
      gap: 16px;
    }

    .order-card {
      background: var(--surface);
      border: 1px solid var(--border);
      border-radius: var(--radius);
      padding: 20px;
      box-shadow: var(--shadow);
      display: flex;
      justify-content: space-between;
      align-items: center;
      gap: 20px;
      flex-wrap: wrap;
    }

    .order-card.unscheduled {
      border-left: 5px solid var(--warning);
    }

    .order-card.scheduled {
      border-left: 5px solid var(--success);
    }

    .order-info {
      flex: 1;
      min-width: 260px;
    }

    .order-meta {
      display: flex;
      align-items: center;
      gap: 10px;
      margin-bottom: 8px;
      flex-wrap: wrap;
    }

    .tracking-id {
      font-family: monospace;
      font-size: 0.85rem;
      background: var(--bg);
      padding: 3px 8px;
      border-radius: 6px;
      color: var(--text-muted);
      font-weight: 600;
    }

    .courier-name {
      font-size: 0.82rem;
      font-weight: 700;
      color: var(--primary);
    }

    .order-title {
      font-size: 1.1rem;
      font-weight: 700;
      margin-bottom: 6px;
    }

    .order-date {
      font-size: 0.9rem;
      color: var(--text-muted);
      margin-bottom: 10px;
    }

    .status-pill {
      display: inline-flex;
      align-items: center;
      gap: 6px;
      padding: 6px 12px;
      border-radius: 999px;
      font-size: 0.82rem;
      font-weight: 700;
    }

    .status-unscheduled {
      background: var(--warning-bg);
      color: var(--warning);
    }

    .status-scheduled {
      background: var(--success-bg);
      color: var(--success);
    }

    .note-preview {
      margin-top: 8px;
      font-size: 0.82rem;
      color: var(--text-muted);
    }

    .modal-overlay {
      position: fixed;
      inset: 0;
      background: rgba(15, 23, 42, 0.55);
      backdrop-filter: blur(3px);
      display: none;
      align-items: center;
      justify-content: center;
      padding: 16px;
      z-index: 50;
    }

    .modal-overlay.open {
      display: flex;
    }

    .modal {
      background: var(--surface);
      border-radius: 18px;
      width: 100%;
      max-width: 560px;
      max-height: 90vh;
      overflow-y: auto;
      padding: 24px;
      box-shadow: 0 20px 50px rgba(0, 0, 0, 0.2);
      animation: slideUp 0.2s ease;
    }

    @keyframes slideUp {
      from { transform: translateY(15px); opacity: 0; }
      to { transform: translateY(0); opacity: 1; }
    }

    .modal-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 18px;
    }

    .modal-header h2 {
      font-size: 1.2rem;
      font-weight: 800;
    }

    .close-btn {
      background: var(--bg);
      border: none;
      width: 32px;
      height: 32px;
      border-radius: 50%;
      font-size: 1.1rem;
      cursor: pointer;
      color: var(--text-muted);
    }

    .form-group {
      margin-bottom: 18px;
    }

    .form-label {
      display: block;
      font-size: 0.85rem;
      font-weight: 700;
      margin-bottom: 8px;
      color: var(--text-main);
    }

    .input-field {
      width: 100%;
      padding: 10px 12px;
      border: 1px solid var(--border);
      border-radius: 10px;
      font-size: 0.92rem;
    }

    .date-grid {
      display: grid;
      grid-template-columns: repeat(3, 1fr);
      gap: 10px;
    }

    .date-option {
      border: 1px solid var(--border);
      border-radius: 10px;
      padding: 10px;
      text-align: center;
      cursor: pointer;
      background: var(--surface);
      transition: all 0.15s;
    }

    .date-option.selected {
      border-color: var(--primary);
      background: var(--primary-light);
      color: var(--primary);
      font-weight: 700;
    }

    .slot-section-title {
      font-size: 0.78rem;
      text-transform: uppercase;
      letter-spacing: 0.5px;
      color: var(--text-muted);
      font-weight: 700;
      margin: 14px 0 8px;
      display: flex;
      justify-content: space-between;
      gap: 8px;
      flex-wrap: wrap;
    }

    .recommended-tag {
      color: var(--success);
      font-weight: 700;
    }

    .office-tag {
      color: var(--warning);
      font-weight: 600;
    }

    .slots-grid {
      display: grid;
      grid-template-columns: repeat(auto-fill, minmax(150px, 1fr));
      gap: 10px;
    }

    .slot-btn {
      border: 1px solid var(--border);
      background: var(--surface);
      border-radius: 10px;
      padding: 11px 10px;
      text-align: left;
      cursor: pointer;
      transition: all 0.15s;
    }

    .slot-btn:hover:not(:disabled) {
      border-color: var(--primary);
    }

    .slot-btn.selected {
      border: 2px solid var(--primary);
      background: var(--primary-light);
    }

    .slot-btn.recommended {
      border-color: #86efac;
      background: #f0fdf4;
    }

    .slot-btn.recommended.selected {
      border: 2px solid var(--success);
      background: var(--success-bg);
    }

    .slot-time {
      font-size: 0.88rem;
      font-weight: 700;
      display: block;
    }

    .slot-meta {
      font-size: 0.74rem;
      color: var(--text-muted);
      margin-top: 2px;
      display: block;
    }

    .chips {
      display: flex;
      flex-wrap: wrap;
      gap: 8px;
      margin-bottom: 10px;
    }

    .chip {
      border: 1px solid var(--border);
      background: var(--bg);
      padding: 6px 12px;
      border-radius: 999px;
      font-size: 0.8rem;
      cursor: pointer;
    }

    .chip.active {
      background: var(--primary);
      color: white;
      border-color: var(--primary);
    }

    .toast {
      position: fixed;
      bottom: 24px;
      right: 24px;
      background: #0f172a;
      color: white;
      padding: 14px 20px;
      border-radius: 12px;
      font-size: 0.9rem;
      font-weight: 600;
      box-shadow: 0 10px 30px rgba(0, 0, 0, 0.2);
      transform: translateY(100px);
      opacity: 0;
      transition: all 0.3s ease;
      z-index: 100;
    }

    .toast.show {
      transform: translateY(0);
      opacity: 1;
    }

    @media (max-width: 600px) {
      .date-grid {
        grid-template-columns: 1fr;
      }
      .order-actions {
        width: 100%;
      }
      .order-actions .btn {
        width: 100%;
        justify-content: center;
      }
    }
  </style>
</head>
<body>

  <header>
    <div class="nav-container">
      <div class="brand">
        <div class="brand-icon">??</div>
        <span>TimeMyDrop</span>
      </div>
      <div class="header-actions">
        <button class="btn btn-outline btn-sm" onclick="openRoutineModal()">
          ?? My Home Hours: <span id="homeHoursDisplay">7 PM - 10 PM</span>
        </button>
        <button class="btn btn-primary btn-sm" onclick="openAddOrderModal()">
          + Add Order
        </button>
      </div>
    </div>
  </header>

  <main>
    <div class="sms-banner" id="smsBanner">
      <div class="sms-content">
        <div style="font-size: 1.8rem;">??</div>
        <div class="sms-text">
          <span class="sms-badge">New Delivery SMS Received</span>
          <h3>"Your order #ORD-3092 will arrive on 3rd Dec."</h3>
          <p>At the office until 5 PM and home by 7 PM? Lock in a 7:00 PM – 8:00 PM slot so the delivery agent doesn't call repeatedly.</p>
        </div>
      </div>
      <button class="btn btn-primary" onclick="openSlotModal('ORD-3092')">
        Choose 3rd Dec Timing ?
      </button>
    </div>

    <div class="top-grid">
      <div class="stat-card">
        <div class="stat-label">Upcoming Deliveries</div>
        <div class="stat-value" id="statTotal">0</div>
        <div class="stat-sub">Active orders tracked</div>
      </div>
      <div class="stat-card">
        <div class="stat-label">Time Slots Confirmed</div>
        <div class="stat-value" id="statScheduled" style="color: var(--success);">0</div>
        <div class="stat-sub">Zero surprise calls</div>
      </div>
      <div class="stat-card">
        <div class="stat-label">Needs Your Timing</div>
        <div class="stat-value" id="statPending" style="color: var(--warning);">0</div>
        <div class="stat-sub">Pick a slot before dispatch</div>
      </div>
    </div>

    <div class="section-header">
      <h2 class="section-title">Your Scheduled Deliveries</h2>
      <div class="tabs">
        <button class="tab active" onclick="setFilter('all', this)">All</button>
        <button class="tab" onclick="setFilter('unscheduled', this)">Needs Timing</button>
        <button class="tab" onclick="setFilter('scheduled', this)">Confirmed</button>
      </div>
    </div>

    <div class="orders-list" id="ordersContainer"></div>
  </main>

  <div class="modal-overlay" id="slotModal">
    <div class="modal">
      <div class="modal-header">
        <div>
          <h2>Choose Delivery Timing</h2>
          <p id="modalOrderSubtitle" style="font-size: 0.85rem; color: var(--text-muted); margin-top: 2px;"></p>
        </div>
        <button class="close-btn" onclick="closeModal('slotModal')">?</button>
      </div>

      <div class="form-group">
        <label class="form-label">1. Confirm Delivery Date</label>
        <div class="date-grid" id="dateSelector"></div>
      </div>

      <div class="form-group">
        <label class="form-label">2. Pick When You Are At Home (1-Hour Window)</label>
        <div id="slotsContainer"></div>
      </div>

      <div class="form-group">
        <label class="form-label">3. Delivery Agent Instructions (Avoid Unnecessary Calls)</label>
        <div class="chips" id="instructionChips">
          <span class="chip" onclick="toggleChip(this)">No need to call, I'll be home</span>
          <span class="chip" onclick="toggleChip(this)">Call 10 mins before arrival</span>
          <span class="chip" onclick="toggleChip(this)">Leave with security if delayed</span>
        </div>
        <input type="text" id="customNote" class="input-field" placeholder="e.g., Ring doorbell once, gate code #1234..." />
      </div>

      <div style="display: flex; gap: 10px; justify-content: flex-end; margin-top: 20px;">
        <button class="btn btn-outline" onclick="closeModal('slotModal')">Cancel</button>
        <button class="btn btn-primary" onclick="confirmSlot()">Confirm Delivery Time</button>
      </div>
    </div>
  </div>

  <div class="modal-overlay" id="routineModal">
    <div class="modal" style="max-width: 440px;">
      <div class="modal-header">
        <h2>Set Your Daily Routine</h2>
        <button class="close-btn" onclick="closeModal('routineModal')">?</button>
      </div>
      <p style="font-size: 0.88rem; color: var(--text-muted); margin-bottom: 16px;">
        Tell us when you leave for the office and when you return home. We will automatically highlight the best delivery slots for you.
      </p>

      <div class="form-group">
        <label class="form-label">Office / Busy Hours (Do Not Deliver)</label>
        <div style="display: flex; gap: 10px; align-items: center;">
          <select id="officeStart" class="input-field">
            <option value="9">9:00 AM</option>
            <option value="10" selected>10:00 AM</option>
          </select>
          <span>to</span>
          <select id="officeEnd" class="input-field">
            <option value="17" selected>5:00 PM</option>
            <option value="18">6:00 PM</option>
            <option value="19">7:00 PM</option>
          </select>
        </div>
      </div>

      <div class="form-group">
        <label class="form-label">Home Hours (Preferred Delivery Window)</label>
        <div style="display: flex; gap: 10px; align-items: center;">
          <select id="homeStart" class="input-field">
            <option value="18">6:00 PM</option>
            <option value="19" selected>7:00 PM</option>
            <option value="20">8:00 PM</option>
          </select>
          <span>to</span>
          <select id="homeEnd" class="input-field">
            <option value="21">9:00 PM</option>
            <option value="22" selected>10:00 PM</option>
          </select>
        </div>
      </div>

      <div style="display: flex; gap: 10px; justify-content: flex-end;">
        <button class="btn btn-outline" onclick="closeModal('routineModal')">Cancel</button>
        <button class="btn btn-primary" onclick="saveRoutine()">Save My Routine</button>
      </div>
    </div>
  </div>

  <div class="modal-overlay" id="addOrderModal">
    <div class="modal" style="max-width: 440px;">
      <div class="modal-header">
        <h2>Add Upcoming Delivery</h2>
        <button class="close-btn" onclick="closeModal('addOrderModal')">?</button>
      </div>
      <div class="form-group">
        <label class="form-label">Item Name</label>
        <input type="text" id="newItemName" class="input-field" placeholder="e.g., Mechanical Keyboard" />
      </div>
      <div class="form-group">
        <label class="form-label">Courier / Store</label>
        <input type="text" id="newCourier" class="input-field" placeholder="e.g., Amazon / BlueDart" />
      </div>
      <div class="form-group">
        <label class="form-label">Expected Arrival Date</label>
        <select id="newDate" class="input-field">
          <option value="3rd Dec">3rd Dec (Thu)</option>
          <option value="4th Dec">4th Dec (Fri)</option>
          <option value="5th Dec">5th Dec (Sat)</option>
        </select>
      </div>
      <div style="display: flex; gap: 10px; justify-content: flex-end;">
        <button class="btn btn-outline" onclick="closeModal('addOrderModal')">Cancel</button>
        <button class="btn btn-primary" onclick="addNewOrder()">Add & Pick Slot</button>
      </div>
    </div>
  </div>

  <div class="toast" id="toast"></div>

  <script>
    const defaultOrders = [
      {
        id: "ORD-3092",
        item: "Wireless Noise-Canceling Headphones",
        courier: "BlueDart Express • Amazon",
        date: "3rd Dec",
        slot: null,
        note: ""
      },
      {
        id: "ORD-4118",
        item: "Ergonomic Office Laptop Stand",
        courier: "Delhivery • Flipkart",
        date: "3rd Dec",
        slot: "7:00 PM – 8:00 PM",
        note: "No need to call, I'll be home"
      },
      {
        id: "ORD-5820",
        item: "Running Shoes (Size 9)",
        courier: "Ecom Express • Myntra",
        date: "4th Dec",
        slot: null,
        note: ""
      }
    ];

    const availableDates = [
      { label: "3rd Dec", sub: "Thursday" },
      { label: "4th Dec", sub: "Friday" },
      { label: "5th Dec", sub: "Saturday" }
    ];

    const timeSlotsData = [
      { id: "09-10", label: "9:00 AM – 10:00 AM", startHour: 9, endHour: 10, status: "Available" },
      { id: "10-12", label: "10:00 AM – 12:00 PM", startHour: 10, endHour: 12, status: "Available" },
      { id: "12-15", label: "12:00 PM – 3:00 PM", startHour: 12, endHour: 15, status: "Available" },
      { id: "15-17", label: "3:00 PM – 5:00 PM", startHour: 15, endHour: 17, status: "Few slots left" },
      { id: "17-18", label: "5:00 PM – 6:00 PM", startHour: 17, endHour: 18, status: "Commute time" },
      { id: "18-19", label: "6:00 PM – 7:00 PM", startHour: 18, endHour: 19, status: "Available" },
      { id: "19-20", label: "7:00 PM – 8:00 PM", startHour: 19, endHour: 20, status: "Fastest match" },
      { id: "20-21", label: "8:00 PM – 9:00 PM", startHour: 20, endHour: 21, status: "Available" },
      { id: "21-22", label: "9:00 PM – 10:00 PM", startHour: 21, endHour: 22, status: "Limited" }
    ];

    let orders = JSON.parse(localStorage.getItem("tmd_orders")) || defaultOrders;
    let routine = JSON.parse(localStorage.getItem("tmd_routine")) || {
      officeStart: 10,
      officeEnd: 17,
      homeStart: 19,
      homeEnd: 22
    };
    let currentFilter = "all";
    let activeOrderId = null;
    let selectedDate = null;
    let selectedSlotLabel = null;

    function init() {
      updateRoutineDisplay();
      renderOrders();
    }

    function saveState() {
      localStorage.setItem("tmd_orders", JSON.stringify(orders));
      localStorage.setItem("tmd_routine", JSON.stringify(routine));
    }

    function formatHour(h) {
      const ampm = h >= 12 ? "PM" : "AM";
      const hour12 = h % 12 === 0 ? 12 : h % 12;
      return `${hour12} ${ampm}`;
    }

    function updateRoutineDisplay() {
      document.getElementById("homeHoursDisplay").textContent =
        `${formatHour(routine.homeStart)} - ${formatHour(routine.homeEnd)}`;
      document.getElementById("officeStart").value = routine.officeStart;
      document.getElementById("officeEnd").value = routine.officeEnd;
      document.getElementById("homeStart").value = routine.homeStart;
      document.getElementById("homeEnd").value = routine.homeEnd;
    }

    function renderOrders() {
      const container = document.getElementById("ordersContainer");
      container.innerHTML = "";

      const scheduledCount = orders.filter(o => o.slot !== null).length;
      const pendingCount = orders.length - scheduledCount;

      document.getElementById("statTotal").textContent = orders.length;
      document.getElementById("statScheduled").textContent = scheduledCount;
      document.getElementById("statPending").textContent = pendingCount;

      const smsOrder = orders.find(o => o.id === "ORD-3092");
      const banner = document.getElementById("smsBanner");
      banner.style.display = smsOrder && smsOrder.slot ? "none" : "flex";

      const filtered = orders.filter(order => {
        if (currentFilter === "unscheduled") return !order.slot;
        if (currentFilter === "scheduled") return !!order.slot;
        return true;
      });

      if (filtered.length === 0) {
        container.innerHTML = `
          <div style="text-align:center; padding: 40px; background: white; border-radius: 14px; border: 1px solid var(--border); color: var(--text-muted);">
            No deliveries in this category.
          </div>`;
        return;
      }

      filtered.forEach(order => {
        const isScheduled = Boolean(order.slot);
        const card = document.createElement("div");
        card.className = `order-card ${isScheduled ? "scheduled" : "unscheduled"}`;

        card.innerHTML = `
          <div class="order-info">
            <div class="order-meta">
              <span class="tracking-id">#${order.id}</span>
              <span class="courier-name">${order.courier}</span>
            </div>
            <div class="order-title">${order.item}</div>
            <div class="order-date">?? Expected Arrival: <strong>${order.date}</strong></div>
            ${
              isScheduled
                ? `<div class="status-pill status-scheduled">? Confirmed Slot: ${order.slot}</div>`
                : `<div class="status-pill status-unscheduled">?? No time chosen — Driver might call during office hours</div>`
            }
            ${order.note ? `<div class="note-preview">?? Note: "${order.note}"</div>` : ""}
          </div>
          <div class="order-actions">
            <button class="btn ${isScheduled ? "btn-outline" : "btn-primary"}" onclick="openSlotModal('${order.id}')">
              ${isScheduled ? "Change Timing" : "Choose Time Slot"}
            </button>
          </div>
        `;
        container.appendChild(card);
      });
    }

    function setFilter(filter, btn) {
      currentFilter = filter;
      document.querySelectorAll(".tab").forEach(t => t.classList.remove("active"));
      btn.classList.add("active");
      renderOrders();
    }

    function openSlotModal(orderId) {
      const order = orders.find(o => o.id === orderId);
      if (!order) return;

      activeOrderId = orderId;
      selectedDate = order.date;
      selectedSlotLabel = order.slot;

      document.getElementById("modalOrderSubtitle").textContent = `#${order.id} • ${order.item}`;
      document.getElementById("customNote").value = order.note || "";

      document.querySelectorAll("#instructionChips .chip").forEach(chip => {
        chip.classList.toggle("active", order.note && order.note.includes(chip.textContent));
      });

      renderDateSelector();
      renderTimeSlots();
      document.getElementById("slotModal").classList.add("open");
    }

    function renderDateSelector() {
      const container = document.getElementById("dateSelector");
      container.innerHTML = "";
      availableDates.forEach(d => {
        const div = document.createElement("div");
        div.className = `date-option ${selectedDate === d.label ? "selected" : ""}`;
        div.innerHTML = `<div style="font-size:0.95rem;">${d.label}</div><div style="font-size:0.75rem; opacity:0.8;">${d.sub}</div>`;
        div.onclick = () => {
          selectedDate = d.label;
          renderDateSelector();
        };
        container.appendChild(div);
      });
    }

    function renderTimeSlots() {
      const container = document.getElementById("slotsContainer");
      container.innerHTML = "";

      const homeSlots = timeSlotsData.filter(s => s.startHour >= routine.homeStart && s.endHour <= routine.homeEnd);
      const otherSlots = timeSlotsData.filter(s => !(s.startHour >= routine.homeStart && s.endHour <= routine.homeEnd));

      const homeTitle = document.createElement("div");
      homeTitle.className = "slot-section-title";
      homeTitle.innerHTML = `<span>?? Your Home Hours</span><span class="recommended-tag">Recommended (Zero Missed Calls)</span>`;
      container.appendChild(homeTitle);

      const homeGrid = document.createElement("div");
      homeGrid.className = "slots-grid";
      homeSlots.forEach(slot => homeGrid.appendChild(createSlotButton(slot, true)));
      container.appendChild(homeGrid);

      const otherTitle = document.createElement("div");
      otherTitle.className = "slot-section-title";
      otherTitle.innerHTML = `<span>?? Daytime & Commute Hours</span><span class="office-tag">You may be at office</span>`;
      container.appendChild(otherTitle);

      const otherGrid = document.createElement("div");
      otherGrid.className = "slots-grid";
      otherSlots.forEach(slot => otherGrid.appendChild(createSlotButton(slot, false)));
      container.appendChild(otherGrid);
    }

    function createSlotButton(slot, isRecommended) {
      const btn = document.createElement("button");
      btn.type = "button";
      const isSelected = selectedSlotLabel === slot.label;
      btn.className = `slot-btn ${isRecommended ? "recommended" : ""} ${isSelected ? "selected" : ""}`;
      btn.innerHTML = `
        <span class="slot-time">${slot.label}</span>
        <span class="slot-meta">${isRecommended ? "? Best match" : slot.status}</span>
      `;
      btn.onclick = () => {
        selectedSlotLabel = slot.label;
        renderTimeSlots();
      };
      return btn;
    }

    function toggleChip(chip) {
      chip.classList.toggle("active");
      const activeChips = Array.from(document.querySelectorAll("#instructionChips .chip.active"))
        .map(c => c.textContent);
      document.getElementById("customNote").value = activeChips.join(". ");
    }

    function confirmSlot() {
      if (!selectedSlotLabel) {
        showToast("?? Please select a delivery time slot first.");
        return;
      }
      const orderIndex = orders.findIndex(o => o.id === activeOrderId);
      if (orderIndex !== -1) {
        orders[orderIndex].date = selectedDate;
        orders[orderIndex].slot = selectedSlotLabel;
        orders[orderIndex].note = document.getElementById("customNote").value.trim();
        saveState();
        renderOrders();
        closeModal("slotModal");
        showToast(`? Confirmed! Arriving ${selectedDate} between ${selectedSlotLabel}`);
      }
    }

    function openRoutineModal() {
      document.getElementById("routineModal").classList.add("open");
    }

    function saveRoutine() {
      routine.officeStart = parseInt(document.getElementById("officeStart").value);
      routine.officeEnd = parseInt(document.getElementById("officeEnd").value);
      routine.homeStart = parseInt(document.getElementById("homeStart").value);
      routine.homeEnd = parseInt(document.getElementById("homeEnd").value);
      saveState();
      updateRoutineDisplay();
      closeModal("routineModal");
      showToast("?? Home hours updated! Slots will now adapt to your schedule.");
    }

    function openAddOrderModal() {
      document.getElementById("newItemName").value = "";
      document.getElementById("newCourier").value = "";
      document.getElementById("addOrderModal").classList.add("open");
    }

    function addNewOrder() {
      const item = document.getElementById("newItemName").value.trim() || "Online Parcel";
      const courier = document.getElementById("newCourier").value.trim() || "Express Delivery";
      const date = document.getElementById("newDate").value;
      const newId = "ORD-" + Math.floor(1000 + Math.random() * 9000);

      orders.unshift({
        id: newId,
        item,
        courier,
        date,
        slot: null,
        note: ""
      });

      saveState();
      renderOrders();
      closeModal("addOrderModal");
      openSlotModal(newId);
    }

    function closeModal(id) {
      document.getElementById(id).classList.remove("open");
    }

    function showToast(msg) {
      const toast = document.getElementById("toast");
      toast.textContent = msg;
      toast.classList.add("show");
      setTimeout(() => toast.classList.remove("show"), 3500);
    }

    document.querySelectorAll(".modal-overlay").forEach(overlay => {
      overlay.addEventListener("click", (e) => {
        if (e.target === overlay) overlay.classList.remove("open");
      });
    });

    init();
  </script>
</body>
</html>
