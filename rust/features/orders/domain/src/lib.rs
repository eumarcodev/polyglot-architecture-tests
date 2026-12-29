pub struct OrderLine {
    pub sku: String,
    pub quantity: u64,
}

pub struct Order {
    pub id: u64,
    pub lines: Vec<OrderLine>,
    pub total_cents: u64,
}
