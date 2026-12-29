use billing_application::{InvoiceRepository, issue_invoice};
use billing_infrastructure::InMemoryInvoiceRepository;
use orders_application::place_order;
use orders_domain::OrderLine;
use orders_infrastructure::InMemoryOrderRepository;
use orders_legacy_adapter::LegacyPricing;

#[test]
fn placing_an_order_leads_to_an_invoice() {
    let mut orders = InMemoryOrderRepository::default();
    let mut invoices = InMemoryInvoiceRepository::default();
    let lines = vec![OrderLine {
        sku: "BOOK".into(),
        quantity: 2,
    }];

    let placed = place_order(&mut orders, &LegacyPricing, lines);
    issue_invoice(&mut invoices, placed);

    let invoice = invoices.find_by_order(placed.order_id).expect("invoice");
    assert_eq!(invoice.amount_cents, 6000);
}
