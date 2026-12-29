#[derive(Debug, Clone, Copy)]
pub struct OrderPlaced {
    pub order_id: u64,
    pub total_cents: u64,
}
