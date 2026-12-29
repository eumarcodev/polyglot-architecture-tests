export interface OrderLine {
  readonly sku: string;
  readonly quantity: number;
}

export interface Order {
  readonly id: number;
  readonly lines: readonly OrderLine[];
  readonly totalCents: number;
}
