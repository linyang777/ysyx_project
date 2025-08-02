function reg[6:0]seg_hex(input reg[3:0]a);
	case(a)
		4'd0:seg_hex=7'b1111110;
		4'd1:seg_hex=7'b0110000;
		4'd2:seg_hex=7'b1101101;
		4'd3:seg_hex=7'b1111001;
		4'd4:seg_hex=7'b0110011;
		4'd5:seg_hex=7'b1011011;
		4'd6:seg_hex=7'b1011111;
		4'd7:seg_hex=7'b1110000;
		4'd8:seg_hex=7'b1111111;
		4'd9:seg_hex=7'b1111011;
		4'd10:seg_hex=7'b1110111;
		4'd11:seg_hex=7'b0011111;
		4'd12:seg_hex=7'b1001110;
		4'd14:seg_hex=7'b1001111;
		4'd15:seg_hex=7'b1000111;
		default seg_hex=7'b0;
	endcase
	seg_hex=~seg_hex;
endfunction
//////////////////////////////////////////
function reg reg_input(input reg[7:0]x);
	reg_input = x[4]^x[3]^x[2]^x[0];
endfunction
//////////////////////////////////////
module register_rand8(
		input clk,
		input rst,
		output reg[7:0]x,
		output reg[6:0]seg0,seg1
		);
always@(posedge clk)begin
	if(rst)begin
		x<=8'd0;
		seg1<=~(7'b0);
		seg0<=~(7'b0);
	end else if(x==8'b0)begin
		x<=8'b00000001;
		seg0<=seg_hex(x[3:0]);
		seg1<=seg_hex(x[7:4]);
	end else begin
		x<={reg_input(x),x[7:1]};
		seg0<=seg_hex(x[3:0]);
		seg1<=seg_hex(x[7:4]);
		end
end
endmodule


		
