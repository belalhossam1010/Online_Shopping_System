#include "../src/Orders/Order.h"
#include <iostream>
#include <cassert>

int main() {
    // OrderLine
    OrderLine l("P5101", "Laptop bag", 13.0, 3);
    assert(l.lineTotal() == 39.0);
    assert(l.returnableQty() == 3);
    assert(!l.addReturnedQty(0));       // invalid
    assert(!l.addReturnedQty(4));       // more than ordered
    assert(l.addReturnedQty(2));
    assert(l.returnableQty() == 1);
    assert(!l.addReturnedQty(2));       // only 1 left

    // Order creation
    Order o("O1", "C5101", "2026-12-01", "TRK-0001");
    assert(o.getStatus() == PLACED);
    o.addLine(OrderLine("P5101", "Laptop bag", 13.0, 2));
    o.addLine(OrderLine("P5104", "Wireless mouse", 22.0, 1));
    o.addLine(OrderLine("P5101", "Laptop bag", 13.0, 1));   // merged
    assert(o.getLines().getSize() == 2);
    assert(o.findLine("P5101")->getQuantityOrdered() == 3);
    assert(o.findLine("P9999") == nullptr);
    assert(o.calculateTotal() == 61.0);

    // Status flow F1-T1 .. F1-T4
    assert(!o.canReturn("2026-12-02"));                  // not delivered yet
    assert(o.advanceStatus("2026-12-02") && o.getStatus() == PROCESSING);
    assert(o.advanceStatus("2026-12-03") && o.getStatus() == SHIPPED);
    assert(!o.advanceStatus("not-a-date"));              // bad date, status unchanged
    assert(o.getStatus() == SHIPPED);
    assert(o.advanceStatus("2026-12-05") && o.getStatus() == DELIVERED);
    assert(o.getDeliveryDate() == "2026-12-05");
    assert(!o.advanceStatus("2026-12-06"));              // already delivered
    assert(o.getStatus() == DELIVERED);

    // Return window (14 days)
    assert(o.canReturn("2026-12-19"));                   // day 14
    assert(!o.canReturn("2026-12-20"));                  // day 15
    assert(!o.canReturn("2026-12-04"));                  // before delivery

    // Return + receipt
    OrderLine* p = o.findLine("P5104");
    assert(p->addReturnedQty(1));
    LinkedList<ReturnRecord> returns;
    returns.insertTail(ReturnRecord("R1", "O1", "C5101", "P5104", 1, "2026-12-10", 22.0));
    returns.insertTail(ReturnRecord("R2", "O2", "C5102", "P5101", 1, "2026-12-10", 13.0)); // other order, ignored
    o.displayReceipt(returns);

    // enum <-> string
    OrderStatus s;
    assert(statusFromString("shipped", s) && s == SHIPPED);
    assert(!statusFromString("cancelled", s));

    // copying an Order must deep-copy its lines
    Order copy = o;
    copy.findLine("P5101")->setQuantityOrdered(99);
    assert(o.findLine("P5101")->getQuantityOrdered() == 3);

    cout << "All Order tests passed.\n";
}
