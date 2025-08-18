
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


		
