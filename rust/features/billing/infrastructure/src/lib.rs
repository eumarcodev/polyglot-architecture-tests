use billing_application::InvoiceRepository;
use billing_domain::Invoice;

#[derive(Default)]
pub struct InMemoryInvoiceRepository {
    invoices: Vec<Invoice>,
}

impl InvoiceRepository for InMemoryInvoiceRepository {
    fn save(&mut self, invoice: Invoice) {
        self.invoices.push(invoice);
    }

    fn find_by_order(&self, order_id: u64) -> Option<&Invoice> {
        self.invoices
            .iter()
            .find(|invoice| invoice.order_id == order_id)
    }
}
