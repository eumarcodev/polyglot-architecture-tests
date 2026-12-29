#[derive(Debug, PartialEq)]
pub struct Invoice {
    pub order_id: u64,
    pub amount_cents: u64,
}
