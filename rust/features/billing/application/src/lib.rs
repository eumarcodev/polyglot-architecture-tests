use billing_domain::Invoice;
use shared::OrderPlaced;

pub trait InvoiceRepository {
    fn save(&mut self, invoice: Invoice);
    fn find_by_order(&self, order_id: u64) -> Option<&Invoice>;
}

pub fn issue_invoice(invoices: &mut impl InvoiceRepository, order: OrderPlaced) {
    invoices.save(Invoice {
        order_id: order.order_id,
        amount_cents: order.total_cents,
    });
}
